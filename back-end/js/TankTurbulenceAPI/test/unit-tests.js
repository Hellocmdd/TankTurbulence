const { expect } = require('chai');
const TestStats = require('./test-stats');

// 模拟Redis客户端
class MockRedisClient {
  constructor() {
    this.data = new Map();
    this.sortedSets = new Map();
    this.isConnected = true;
  }

  async connect() {
    this.isConnected = true;
  }

  get isOpen() {
    return this.isConnected;
  }

  async zAdd(key, items) {
    if (!this.sortedSets.has(key)) {
      this.sortedSets.set(key, new Map());
    }
    const set = this.sortedSets.get(key);
    items.forEach(item => {
      set.set(item.value, item.score);
    });
  }

  async zRevRange(key, start, end, options) {
    if (!this.sortedSets.has(key)) return [];
    const set = this.sortedSets.get(key);
    const sorted = Array.from(set.entries())
      .sort((a, b) => b[1] - a[1])
      .slice(parseInt(start), parseInt(end) + 1);
    
    if (options && options.includes('WITHSCORES')) {
      const result = [];
      sorted.forEach(([value, score]) => {
        result.push(value, score.toString());
      });
      return result;
    }
    return sorted.map(([value]) => value);
  }

  async zRevRank(key, member) {
    if (!this.sortedSets.has(key)) return null;
    const set = this.sortedSets.get(key);
    if (!set.has(member)) return null;
    
    const sorted = Array.from(set.entries()).sort((a, b) => b[1] - a[1]);
    return sorted.findIndex(([value]) => value === member);
  }

  async zScore(key, member) {
    if (!this.sortedSets.has(key)) return null;
    const set = this.sortedSets.get(key);
    return set.get(member) || null;
  }

  async hSet(key, field, value, field2, value2) {
    if (!this.data.has(key)) {
      this.data.set(key, new Map());
    }
    const hash = this.data.get(key);
    hash.set(field, value);
    if (field2 && value2) {
      hash.set(field2, value2);
    }
  }

  async zRem(key, member) {
    if (this.sortedSets.has(key)) {
      this.sortedSets.get(key).delete(member);
    }
  }

  async del(key) {
    this.data.delete(key);
  }
}

// 测试数据验证函数
function validateScoreSubmission(userId, score) {
  if (typeof userId !== 'string' || userId.trim() === '') {
    return { valid: false, error: "Invalid userId" };
  }
  
  if (typeof score !== 'number' || isNaN(score)) {
    return { valid: false, error: "Score must be a valid number" };
  }
  
  return { valid: true };
}

// 测试排行榜查询参数处理
function processLeaderboardParams(query) {
  const userId = query.userId || query.userID || query.id;
  let limit = query.limit ? parseInt(query.limit) : 100;
  
  if (isNaN(limit) || limit < 1) limit = 100;
  if (limit > 1000) limit = 1000;
  
  return { userId, limit };
}

describe('单元测试', function() {
  let testStats;
  let mockRedis;

  beforeEach(function() {
    testStats = new TestStats();
    mockRedis = new MockRedisClient();
  });

  describe('数据验证函数', function() {
    it('应该验证有效的userId和score', function() {
      const result = validateScoreSubmission('testUser', 100);
      expect(result.valid).to.be.true;
      testStats.recordTestResult(true);
    });

    it('应该拒绝空的userId', function() {
      const result = validateScoreSubmission('', 100);
      expect(result.valid).to.be.false;
      expect(result.error).to.equal('Invalid userId');
      testStats.recordTestResult(true);
    });

    it('应该拒绝非数字的score', function() {
      const result = validateScoreSubmission('testUser', 'abc');
      expect(result.valid).to.be.false;
      expect(result.error).to.equal('Score must be a valid number');
      testStats.recordTestResult(true);
    });

    it('应该拒绝NaN的score', function() {
      const result = validateScoreSubmission('testUser', NaN);
      expect(result.valid).to.be.false;
      expect(result.error).to.equal('Score must be a valid number');
      testStats.recordTestResult(true);
    });
  });

  describe('参数处理函数', function() {
    it('应该正确处理标准参数', function() {
      const query = { userId: 'testUser', limit: '50' };
      const result = processLeaderboardParams(query);
      expect(result.userId).to.equal('testUser');
      expect(result.limit).to.equal(50);
      testStats.recordTestResult(true);
    });

    it('应该处理不同的userId参数名', function() {
      const query = { userID: 'testUser', limit: '100' };
      const result = processLeaderboardParams(query);
      expect(result.userId).to.equal('testUser');
      testStats.recordTestResult(true);
    });

    it('应该限制最大limit值', function() {
      const query = { userId: 'testUser', limit: '2000' };
      const result = processLeaderboardParams(query);
      expect(result.limit).to.equal(1000);
      testStats.recordTestResult(true);
    });

    it('应该处理无效的limit值', function() {
      const query = { userId: 'testUser', limit: 'abc' };
      const result = processLeaderboardParams(query);
      expect(result.limit).to.equal(100);
      testStats.recordTestResult(true);
    });
  });

  describe('Redis操作模拟', function() {
    it('应该正确添加分数到排行榜', async function() {
      await mockRedis.zAdd('leaderboard', [
        { score: 100, value: 'user1' },
        { score: 200, value: 'user2' }
      ]);
      
      const result = await mockRedis.zRevRange('leaderboard', 0, 1, ['WITHSCORES']);
      expect(result).to.deep.equal(['user2', '200', 'user1', '100']);
      testStats.recordTestResult(true);
    });

    it('应该正确获取用户排名', async function() {
      await mockRedis.zAdd('leaderboard', [
        { score: 100, value: 'user1' },
        { score: 200, value: 'user2' },
        { score: 150, value: 'user3' }
      ]);
      
      const rank = await mockRedis.zRevRank('leaderboard', 'user3');
      expect(rank).to.equal(1); // user2(200) -> user3(150) -> user1(100)
      testStats.recordTestResult(true);
    });

    it('应该处理不存在的用户', async function() {
      const rank = await mockRedis.zRevRank('leaderboard', 'nonexistent');
      expect(rank).to.be.null;
      testStats.recordTestResult(true);
    });
  });

  afterEach(function() {
    testStats.saveStats();
  });
}); 
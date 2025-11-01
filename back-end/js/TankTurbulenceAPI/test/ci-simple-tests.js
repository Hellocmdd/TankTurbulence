const axios = require('axios');
const { expect } = require('chai');
const TestStats = require('./test-stats');

const BASE_URL = 'http://localhost:3000';
const testStats = new TestStats();

describe('CI简化测试', function() {
  this.timeout(30000);

  before(function() {
    testStats.recordTestStart();
  });

  describe('基础功能测试', function() {
    it('健康检查', async function() {
      const response = await axios.get(`${BASE_URL}/health`);
      expect(response.status).to.equal(200);
      expect(response.data.status).to.equal('OK');
      testStats.recordTestResult(true);
    });

    it('提交分数', async function() {
      const response = await axios.post(`${BASE_URL}/scores`, {
        userId: 'ci_test_user',
        score: 100
      });
      expect(response.status).to.equal(200);
      testStats.recordTestResult(true);
    });

    it('查询排行榜', async function() {
      const response = await axios.get(`${BASE_URL}/leaderboard?userId=ci_test_user`);
      expect(response.status).to.equal(200);
      expect(response.data.currentUser.userId).to.equal('ci_test_user');
      testStats.recordTestResult(true);
    });
  });

  describe('简化性能测试', function() {
    it('健康检查性能', async function() {
      const times = [];
      for (let i = 0; i < 10; i++) {
        const start = Date.now();
        await axios.get(`${BASE_URL}/health`);
        times.push(Date.now() - start);
        await new Promise(resolve => setTimeout(resolve, 100));
      }
      
      const avg = times.reduce((a, b) => a + b, 0) / times.length;
      console.log('健康检查平均响应时间:', avg, 'ms');
      expect(avg).to.be.lessThan(1000);
      testStats.recordTestResult(true);
    });

    it('提交分数性能', async function() {
      const times = [];
      for (let i = 0; i < 5; i++) {
        const start = Date.now();
        await axios.post(`${BASE_URL}/scores`, {
          userId: `perf_test_${i}`,
          score: Math.floor(Math.random() * 1000)
        });
        times.push(Date.now() - start);
        await new Promise(resolve => setTimeout(resolve, 200));
      }
      
      const avg = times.reduce((a, b) => a + b, 0) / times.length;
      console.log('提交分数平均响应时间:', avg, 'ms');
      expect(avg).to.be.lessThan(2000);
      testStats.recordTestResult(true);
    });
  });

  describe('简化并发测试', function() {
    it('小规模并发', async function() {
      const requests = [];
      for (let i = 0; i < 10; i++) {
        requests.push(
          axios.get(`${BASE_URL}/health`).then(() => ({ success: true })).catch(() => ({ success: false }))
        );
      }
      
      const results = await Promise.allSettled(requests);
      const successful = results.filter(r => r.status === 'fulfilled' && r.value.success).length;
      console.log('并发测试成功:', successful, '/', results.length);
      expect(successful).to.be.at.least(8); // 80%成功率
      testStats.recordTestResult(successful >= 8);
    });

    it('混合操作', async function() {
      const requests = [];
      
      // 5个读操作
      for (let i = 0; i < 5; i++) {
        requests.push(
          axios.get(`${BASE_URL}/leaderboard?limit=5`).then(() => ({ success: true })).catch(() => ({ success: false }))
        );
      }
      
      // 5个写操作
      for (let i = 0; i < 5; i++) {
        requests.push(
          axios.post(`${BASE_URL}/scores`, {
            userId: `mixed_test_${i}`,
            score: Math.floor(Math.random() * 1000)
          }).then(() => ({ success: true })).catch(() => ({ success: false }))
        );
      }
      
      const results = await Promise.allSettled(requests);
      const successful = results.filter(r => r.status === 'fulfilled' && r.value.success).length;
      console.log('混合操作成功:', successful, '/', results.length);
      expect(successful).to.be.at.least(8); // 80%成功率
      testStats.recordTestResult(successful >= 8);
    });
  });

  describe('错误处理测试', function() {
    it('无效请求', async function() {
      try {
        await axios.post(`${BASE_URL}/scores`, { userId: '', score: 'invalid' });
        expect.fail('应该抛出错误');
      } catch (error) {
        expect(error.response.status).to.equal(400);
        testStats.recordTestResult(true);
      }
    });

    it('不存在的用户', async function() {
      const response = await axios.get(`${BASE_URL}/leaderboard?userId=nonexistent_user`);
      expect(response.status).to.equal(200);
      expect(response.data.currentUser).to.be.null;
      testStats.recordTestResult(true);
    });
  });

  after(function() {
    testStats.saveStats();
  });
}); 
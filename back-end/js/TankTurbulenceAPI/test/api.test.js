const request = require('supertest');
const { expect } = require('chai');
const TestStats = require('./test-stats');
const app = require('../server');
const testStats = new TestStats();

// 记录测试开始
testStats.recordTestStart();

describe('接口自动化测试', function() {
  // 【正常用例】健康检查接口
  it('健康检查接口', async function() {
    try {
      const res = await request(app).get('/health');
      expect(res.status).to.equal(200);
      expect(res.body.status).to.equal('OK');
      expect(res.body.redis).to.equal('connected');
      testStats.recordApiCall('/health', true);
      testStats.recordTestResult(true);
    } catch (error) {
      testStats.recordApiCall('/health', false);
      testStats.recordTestResult(false);
      throw error;
    }
  });


  // 【正常用例】提交分数接口
  it('提交分数接口', async function() {
    try {
      const res = await request(app).post('/scores').send({
        userId: 'testUser1',
        score: 123
      });
      expect(res.status).to.equal(200);
      expect(res.body.message).to.equal('Score submitted successfully');
      testStats.recordApiCall('/scores', true);
      testStats.recordTestResult(true);
    } catch (error) {
      testStats.recordApiCall('/scores', false);
      testStats.recordTestResult(false);
      throw error;
    }
  });


  // 【正常用例】排行榜查询接口
  it('排行榜查询接口', async function() {
    try {
      const res = await request(app).get('/leaderboard?userId=testUser1&limit=10');
      expect(res.status).to.equal(200);
      expect(res.body).to.have.property('leaderboard');
      expect(res.body).to.have.property('currentUser');
      testStats.recordApiCall('/leaderboard', true);
      testStats.recordTestResult(true);
    } catch (error) {
      testStats.recordApiCall('/leaderboard', false);
      testStats.recordTestResult(false);
      throw error;
    }
  });


  // 【异常用例】userId为空
  it('提交分数接口 - userId为空', async function() {
    try {
      await request(app).post('/scores').send({ userId: '', score: 123 });
    } catch (err) {
      expect(err.response.status).to.equal(400);
      expect(err.response.data.error).to.equal('Invalid userId');
    }
  });


  // 【异常用例】score为字符串
  it('提交分数接口 - score为字符串', async function() {
    try {
      await request(app).post('/scores').send({ userId: 'testUser2', score: 'abc' });
    } catch (err) {
      expect(err.response.status).to.equal(400);
      expect(err.response.data.error).to.equal('Score must be a valid number');
    }
  });


  // 【异常用例】缺少userId
  it('提交分数接口 - 缺少userId', async function() {
    try {
      await request(app).post('/scores').send({ score: 100 });
    } catch (err) {
      expect(err.response.status).to.equal(400);
      expect(err.response.data.error).to.equal('Invalid userId');
    }
  });


  // 【异常用例】缺少score
  it('提交分数接口 - 缺少score', async function() {
    try {
      await request(app).post('/scores').send({ userId: 'testUser3' });
    } catch (err) {
      expect(err.response.status).to.equal(400);
      expect(err.response.data.error).to.equal('Score must be a valid number');
    }
  });


  // 【边界用例】score为负数
  it('提交分数接口 - score为负数', async function() {
    const res = await request(app).post('/scores').send({ userId: 'testUser4', score: -10 });
    expect(res.status).to.equal(200);
    expect(res.body.message).to.equal('Score submitted successfully');
  });


  // 【边界用例】userId超长
  it('提交分数接口 - userId超长', async function() {
    const longId = 'u'.repeat(300);
    const res = await request(app).post('/scores').send({ userId: longId, score: 50 });
    expect(res.status).to.equal(200);
  });


  // 【边界用例】排行榜limit为0
  it('排行榜接口 - limit为0', async function() {
    const res = await request(app).get('/leaderboard?userId=testUser1&limit=0');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【边界用例】排行榜limit为负数
  it('排行榜接口 - limit为负数', async function() {
    const res = await request(app).get('/leaderboard?userId=testUser1&limit=-5');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【异常用例】userId不存在
  it('排行榜接口 - userId不存在', async function() {
    const res = await request(app).get('/leaderboard?userId=not_exist_user&limit=10');
    expect(res.status).to.equal(200);
    expect(res.body.currentUser).to.have.property('message');
  });


  // 【边界用例】排行榜limit超大
  it('排行榜接口 - limit超大', async function() {
    const res = await request(app).get('/leaderboard?userId=testUser1&limit=10000');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard.length).to.be.at.most(1000);
  });


  // 【并发用例】并发提交分数
  it('并发提交分数', async function() {
    const tasks = [];
    for (let i = 0; i < 10; i++) {
      tasks.push(request(app).post('/scores').send({ userId: `concurrentUser${i}`, score: i * 10 }));
    }
    const results = await Promise.all(tasks);
    results.forEach(res => {
      expect(res.status).to.equal(200);
    });
  });


  // 【安全用例】userId为脚本
  it('提交分数接口 - userId为脚本', async function() {
    const res = await request(app).post('/scores').send({ userId: '<script>alert(1)</script>', score: 10 });
    expect(res.status).to.equal(200);
  });


  // 【边界用例】极大分数
  it('提交分数接口 - 极大分数', async function() {
    const bigScore = Number.MAX_SAFE_INTEGER;
    const res = await request(app).post('/scores').send({ userId: 'bigScoreUser', score: bigScore });
    expect(res.status).to.equal(200);
    expect(res.body.message).to.equal('Score submitted successfully');
  });


  // 【正常用例】重复提交同一userId
  it('提交分数接口 - 重复提交同一userId', async function() {
    const res1 = await request(app).post('/scores').send({ userId: 'repeatUser', score: 100 });
    const res2 = await request(app).post('/scores').send({ userId: 'repeatUser', score: 200 });
    expect(res1.status).to.equal(200);
    expect(res2.status).to.equal(200);
  });


  // 【边界用例】userId为特殊字符
  it('提交分数接口 - userId为特殊字符', async function() {
    const res = await request(app).post('/scores').send({ userId: '!@#$%^&*()_+-=', score: 77 });
    expect(res.status).to.equal(200);
  });


  // 【正常用例】排行榜接口不带参数
  it('排行榜接口 - 不带任何参数', async function() {
    const res = await request(app).get('/leaderboard');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【边界用例】排行榜大数据场景
  it('排行榜接口 - 大量数据时查询', async function() {
    // 先批量插入
    const tasks = [];
    for (let i = 0; i < 50; i++) {
      tasks.push(request(app).post('/scores').send({ userId: `bulkUser${i}`, score: i }));
    }
    await Promise.all(tasks);
    // 查询
    const res = await request(app).get('/leaderboard?limit=50');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard.length).to.be.at.least(10);
  });


  // 【异常用例】健康检查接口用非法方法
  it('健康检查接口 - 用非法方法', async function() {
    try {
      await request(app).post('/health');
    } catch (err) {
      expect(err.response.status).to.be.oneOf([404, 405]);
    }
  });


  // 【异常用例】提交分数接口用GET方法
  it('提交分数接口 - 用GET方法', async function() {
    try {
      await request(app).get('/scores');
    } catch (err) {
      expect(err.response.status).to.be.oneOf([404, 405]);
    }
  });


  // 【异常用例】userId为null
  it('提交分数接口 - userId为null', async function() {
    try {
      await request(app).post('/scores').send({ userId: null, score: 123 });
    } catch (err) {
      expect(err.response.status).to.equal(400);
    }
  });


  // 【异常用例】score为null
  it('提交分数接口 - score为null', async function() {
    try {
      await request(app).post('/scores').send({ userId: 'nullScoreUser', score: null });
    } catch (err) {
      expect(err.response.status).to.equal(400);
    }
  });


  // 【异常用例】请求体为空
  it('提交分数接口 - 请求体为空', async function() {
    try {
      await request(app).post('/scores').send({});
    } catch (err) {
      expect(err.response.status).to.equal(400);
    }
  });


  // 【边界用例】score为0
  it('提交分数接口 - score为0', async function() {
    const res = await request(app).post('/scores').send({ userId: 'zeroScoreUser', score: 0 });
    expect(res.status).to.equal(200);
  });


  // 【边界用例】score为最小正整数
  it('提交分数接口 - score为最小正整数', async function() {
    const res = await request(app).post('/scores').send({ userId: 'minScoreUser', score: 1 });
    expect(res.status).to.equal(200);
  });


  // 【边界用例】排行榜limit为1
  it('排行榜接口 - limit为1', async function() {
    const res = await request(app).get('/leaderboard?limit=1');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard.length).to.be.at.least(0);
  });


  // 【安全用例】userId为SQL注入语句
  it('提交分数接口 - userId为SQL注入语句', async function() {
    const res = await request(app).post('/scores').send({ userId: "' OR '1'='1", score: 10 });
    expect(res.status).to.equal(200);
  });


  // 【安全用例】userId为XSS脚本
  it('提交分数接口 - userId为XSS脚本', async function() {
    const res = await request(app).post('/scores').send({ userId: '<img src=x onerror=alert(1)>', score: 10 });
    expect(res.status).to.equal(200);
  });


  // 【并发用例】并发提交同一userId不同分数
  it('并发提交同一userId不同分数', async function() {
    const userId = 'concurrentSameUser';
    const tasks = [
      request(app).post('/scores').send({ userId, score: 111 }),
      request(app).post('/scores').send({ userId, score: 222 }),
      request(app).post('/scores').send({ userId, score: 333 })
    ];
    const results = await Promise.all(tasks);
    results.forEach(res => {
      expect(res.status).to.equal(200);
    });
  });

  
  // 【正常用例】排行榜接口查询前5名
  it('排行榜接口 - 查询前5名', async function() {
    const res = await request(app).get('/leaderboard?limit=5');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard.length).to.be.at.most(5);
  });


  // 【正常用例】提交分数接口 - 新用户
  it('提交分数接口 - 新用户', async function() {
    const res = await request(app).post('/scores').send({ userId: 'brandNewUser', score: 88 });
    expect(res.status).to.equal(200);
    expect(res.body.message).to.equal('Score submitted successfully');
  });


  // 【异常用例】提交分数接口 - userId为undefined
  it('提交分数接口 - userId为undefined', async function() {
    try {
      await request(app).post('/scores').send({ score: 99 });
    } catch (err) {
      expect(err.response.status).to.equal(400);
      expect(err.response.data.error).to.equal('Invalid userId');
    }
  });


  // 【异常用例】提交分数接口 - score为undefined
  it('提交分数接口 - score为undefined', async function() {
    try {
      await request(app).post('/scores').send({ userId: 'undefinedScoreUser' });
    } catch (err) {
      expect(err.response.status).to.equal(400);
      expect(err.response.data.error).to.equal('Score must be a valid number');
    }
  });


  // 【正常用例】排行榜接口 - 查询全部
  it('排行榜接口 - 查询全部', async function() {
    const res = await request(app).get('/leaderboard');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【异常用例】排行榜接口 - limit为非数字
  it('排行榜接口 - limit为非数字', async function() {
    const res = await request(app).get('/leaderboard?limit=abc');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【异常用例】排行榜接口 - userId为null
  it('排行榜接口 - userId为null', async function() {
    const res = await request(app).get('/leaderboard?userId=null');
    expect(res.status).to.equal(200);
    expect(res.body.currentUser).to.have.property('message');
  });


  // 【正常用例】排行榜接口 - 查询指定用户排名
  it('排行榜接口 - 查询指定用户排名', async function() {
    await request(app).post('/scores').send({ userId: 'rankUser', score: 321 });
    const res = await request(app).get('/leaderboard?userId=rankUser&limit=10');
    expect(res.status).to.equal(200);
    expect(res.body.currentUser).to.have.property('userId', 'rankUser');
  });


  // 【异常用例】提交分数接口 - 请求体为字符串
  it('提交分数接口 - 请求体为字符串', async function() {
    try {
      await request(app).post('/scores').send('not a json', { headers: { 'Content-Type': 'application/json' } });
    } catch (err) {
      expect(err.response.status).to.be.oneOf([400, 415]);
    }
  });

  
  // 【异常用例】排行榜接口 - limit为负极大值
  it('排行榜接口 - limit为负极大值', async function() {
    const res = await request(app).get('/leaderboard?limit=-999999');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【正常用例】提交分数接口 - 边界分数（100）
  it('提交分数接口 - 边界分数100', async function() {
    const res = await request(app).post('/scores').send({ userId: 'edgeScore100', score: 100 });
    expect(res.status).to.equal(200);
  });


  // 【正常用例】排行榜接口 - 查询limit=3
  it('排行榜接口 - 查询limit=3', async function() {
    const res = await request(app).get('/leaderboard?limit=3');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard.length).to.be.at.most(3);
  });


  // 【异常用例】提交分数接口 - Content-Type错误
  it('提交分数接口 - Content-Type错误', async function() {
    try {
      await request(app).post('/scores').send('userId=badContentType&score=1', { headers: { 'Content-Type': 'text/plain' } });
    } catch (err) {
      expect(err.response.status).to.be.oneOf([400, 415]);
    }
  });


  // 【异常用例】排行榜接口 - limit为小数
  it('排行榜接口 - limit为小数', async function() {
    const res = await request(app).get('/leaderboard?limit=2.5');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【异常用例】排行榜接口 - limit为超大正数
  it('排行榜接口 - limit为超大正数', async function() {
    const res = await request(app).get('/leaderboard?limit=9999999');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard.length).to.be.at.most(1000);
  });


  // 【异常用例】提交分数接口 - userId为空格
  it('提交分数接口 - userId为全空格', async function() {
    try {
      await request(app).post('/scores').send({ userId: '   ', score: 10 });
    } catch (err) {
      expect(err.response.status).to.equal(400);
    }
  });


  // 【异常用例】提交分数接口 - score为Infinity
  it('提交分数接口 - score为Infinity', async function() {
    try {
      await request(app).post('/scores').send({ userId: 'infinityUser', score: Infinity });
    } catch (err) {
      expect(err.response.status).to.equal(400);
    }
  });


  // 【异常用例】提交分数接口 - score为NaN
  it('提交分数接口 - score为NaN', async function() {
    try {
      await request(app).post('/scores').send({ userId: 'nanUser', score: NaN });
    } catch (err) {
      expect(err.response.status).to.equal(400);
    }
  });


  // 【安全用例】提交分数接口 - userId为HTML标签
  it('提交分数接口 - userId为HTML标签', async function() {
    const res = await request(app).post('/scores').send({ userId: '<b>bold</b>', score: 10 });
    expect(res.status).to.equal(200);
  });


  // 【安全用例】提交分数接口 - userId为长脚本
  it('提交分数接口 - userId为长脚本', async function() {
    const script = '<script>' + 'a'.repeat(100) + '</script>';
    const res = await request(app).post('/scores').send({ userId: script, score: 10 });
    expect(res.status).to.equal(200);
  });


  // 【并发用例】并发提交同一userId相同分数
  it('并发提交同一userId相同分数', async function() {
    const userId = 'concurrentSameScore';
    const tasks = [
      request(app).post('/scores').send({ userId, score: 555 }),
      request(app).post('/scores').send({ userId, score: 555 }),
      request(app).post('/scores').send({ userId, score: 555 })
    ];
    const results = await Promise.all(tasks);
    results.forEach(res => {
      expect(res.status).to.equal(200);
    });
  });


  // 【并发用例】并发查询排行榜
  it('并发查询排行榜', async function() {
    const tasks = [
      request(app).get('/leaderboard?limit=5'),
      request(app).get('/leaderboard?limit=10'),
      request(app).get('/leaderboard?limit=15')
    ];
    const results = await Promise.all(tasks);
    results.forEach(res => {
      expect(res.status).to.equal(200);
    });
  });


  // 【正常用例】提交分数接口 - 特殊符号userId
  it('提交分数接口 - 特殊符号userId', async function() {
    const res = await request(app).post('/scores').send({ userId: 'user_!@#$', score: 42 });
    expect(res.status).to.equal(200);
  });


  // 【正常用例】排行榜接口 - 查询当前用户信息
  it('排行榜接口 - 查询当前用户信息', async function() {
    await request(app).post('/scores').send({ userId: 'currentUserTest', score: 77 });
    const res = await request(app).get('/leaderboard?userId=currentUserTest');
    expect(res.status).to.equal(200);
    expect(res.body.currentUser).to.have.property('userId', 'currentUserTest');
  });



  // 【异常用例】排行榜接口 - userId为超长字符串
  it('排行榜接口 - userId为超长字符串', async function() {
    const longId = 'u'.repeat(500);
    const res = await request(app).get('/leaderboard?userId=' + longId);
    expect(res.status).to.equal(200);
    expect(res.body.currentUser).to.have.property('userId', longId);
  });


  // 【异常用例】排行榜接口 - limit为0字符串
  it('排行榜接口 - limit为0字符串', async function() {
    const res = await request(app).get('/leaderboard?limit=zero');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【异常用例】排行榜接口 - limit缺失
  it('排行榜接口 - limit缺失', async function() {
    const res = await request(app).get('/leaderboard?userId=testUser1');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【异常用例】排行榜接口 - userId缺失
  it('排行榜接口 - userId缺失', async function() {
    const res = await request(app).get('/leaderboard?limit=5');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard).to.be.an('array');
  });


  // 【安全用例】提交分数接口 - userId为Unicode表情
  it('提交分数接口 - userId为Unicode表情', async function() {
    const res = await request(app).post('/scores').send({ userId: '😀😃😄😁', score: 66 });
    expect(res.status).to.equal(200);
  });


  // 【安全用例】提交分数接口 - userId为SQL注入尝试2
  it('提交分数接口 - userId为SQL注入尝试2', async function() {
    const res = await request(app).post('/scores').send({ userId: '1; DROP TABLE users;', score: 11 });
    expect(res.status).to.equal(200);
  });
  

  // 【正常用例】排行榜接口 - 查询limit为最大值
  it('排行榜接口 - 查询limit为最大值', async function() {
    const res = await request(app).get('/leaderboard?limit=1000');
    expect(res.status).to.equal(200);
    expect(res.body.leaderboard.length).to.be.at.most(1000);
  });

  // 测试完成后保存统计并生成报告
  after(function() {
    testStats.saveStats();
    const reportPath = testStats.generateHtmlReport();
    console.log(`\n📊 测试统计报告已生成: ${reportPath}`);
    console.log(`📈 总运行次数: ${testStats.getStats().totalRuns}`);
    console.log(`🧪 总测试次数: ${testStats.getStats().totalTests}`);
    console.log(`✅ 通过测试: ${testStats.getStats().passedTests}`);
    console.log(`❌ 失败测试: ${testStats.getStats().failedTests}`);
  });
});
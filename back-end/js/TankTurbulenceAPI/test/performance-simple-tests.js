const axios = require('axios');
const { expect } = require('chai');
const TestStats = require('./test-stats');

const BASE_URL = 'http://localhost:3000';
const testStats = new TestStats();

describe('简化性能测试', function() {
  this.timeout(30000);

  before(function() {
    testStats.recordTestStart();
  });

  describe('单接口性能测试', function() {
    it('健康检查接口性能测试', async function() {
      const times = [];
      
      for (let i = 0; i < 20; i++) {
        const start = Date.now();
        try {
          await axios.get(`${BASE_URL}/health`);
          times.push(Date.now() - start);
        } catch (error) {
          times.push(Date.now() - start);
        }
        await new Promise(resolve => setTimeout(resolve, 50));
      }
      
      const avg = times.reduce((a, b) => a + b, 0) / times.length;
      const min = Math.min(...times);
      const max = Math.max(...times);
      
      console.log('健康检查性能统计:', { count: times.length, avg: Math.round(avg), min, max });
      
      expect(avg).to.be.lessThan(500); // 平均响应时间小于500ms
      testStats.recordTestResult(avg < 500);
    });

    it('提交分数接口性能测试', async function() {
      const times = [];
      
      for (let i = 0; i < 10; i++) {
        const start = Date.now();
        try {
          await axios.post(`${BASE_URL}/scores`, {
            userId: `perf_test_user_${i}_${Date.now()}`,
            score: Math.floor(Math.random() * 1000)
          });
          times.push(Date.now() - start);
        } catch (error) {
          times.push(Date.now() - start);
        }
        await new Promise(resolve => setTimeout(resolve, 100));
      }
      
      const avg = times.reduce((a, b) => a + b, 0) / times.length;
      const min = Math.min(...times);
      const max = Math.max(...times);
      
      console.log('提交分数性能统计:', { count: times.length, avg: Math.round(avg), min, max });
      
      expect(avg).to.be.lessThan(1000); // 平均响应时间小于1秒
      testStats.recordTestResult(avg < 1000);
    });

    it('排行榜查询接口性能测试', async function() {
      const times = [];
      
      for (let i = 0; i < 15; i++) {
        const start = Date.now();
        try {
          await axios.get(`${BASE_URL}/leaderboard?limit=10`);
          times.push(Date.now() - start);
        } catch (error) {
          times.push(Date.now() - start);
        }
        await new Promise(resolve => setTimeout(resolve, 50));
      }
      
      const avg = times.reduce((a, b) => a + b, 0) / times.length;
      const min = Math.min(...times);
      const max = Math.max(...times);
      
      console.log('排行榜查询性能统计:', { count: times.length, avg: Math.round(avg), min, max });
      
      expect(avg).to.be.lessThan(800); // 平均响应时间小于800ms
      testStats.recordTestResult(avg < 800);
    });
  });

  describe('简化并发性能测试', function() {
    it('小规模并发性能测试', async function() {
      const requests = [];
      
      // 创建5个并发请求
      for (let i = 0; i < 5; i++) {
        requests.push(async () => {
          const start = Date.now();
          try {
            await axios.get(`${BASE_URL}/health`);
            return { success: true, duration: Date.now() - start };
          } catch (error) {
            return { success: false, duration: Date.now() - start, error: error.message };
          }
        });
      }

      const results = await Promise.allSettled(requests.map(req => req()));
      
      const successful = results.filter(r => r.status === 'fulfilled' && r.value.success).length;
      const times = results.filter(r => r.status === 'fulfilled').map(r => r.value.duration);
      const avgTime = times.reduce((a, b) => a + b, 0) / times.length;
      
      console.log('小规模并发性能:', { successful, total: results.length, avgTime: Math.round(avgTime) });
      
      expect(successful).to.be.at.least(4); // 至少80%成功
      expect(avgTime).to.be.lessThan(1000); // 平均响应时间小于1秒
      testStats.recordTestResult(successful >= 4 && avgTime < 1000);
    });

    it('混合操作性能测试', async function() {
      const requests = [];
      
      // 3个读操作
      for (let i = 0; i < 3; i++) {
        requests.push(async () => {
          const start = Date.now();
          try {
            await axios.get(`${BASE_URL}/leaderboard?limit=5`);
            return { success: true, duration: Date.now() - start, type: 'read' };
          } catch (error) {
            return { success: false, duration: Date.now() - start, type: 'read', error: error.message };
          }
        });
      }
      
      // 2个写操作
      for (let i = 0; i < 2; i++) {
        requests.push(async () => {
          const start = Date.now();
          try {
            await axios.post(`${BASE_URL}/scores`, {
              userId: `mixed_perf_${i}_${Date.now()}`,
              score: Math.floor(Math.random() * 1000)
            });
            return { success: true, duration: Date.now() - start, type: 'write' };
          } catch (error) {
            return { success: false, duration: Date.now() - start, type: 'write', error: error.message };
          }
        });
      }

      const results = await Promise.allSettled(requests.map(req => req()));
      
      const successful = results.filter(r => r.status === 'fulfilled' && r.value.success).length;
      const times = results.filter(r => r.status === 'fulfilled').map(r => r.value.duration);
      const avgTime = times.reduce((a, b) => a + b, 0) / times.length;
      
      console.log('混合操作性能:', { successful, total: results.length, avgTime: Math.round(avgTime) });
      
      expect(successful).to.be.at.least(4); // 至少80%成功
      expect(avgTime).to.be.lessThan(1500); // 平均响应时间小于1.5秒
      testStats.recordTestResult(successful >= 4 && avgTime < 1500);
    });
  });

  describe('持续性能监控', function() {
    it('短时间性能监控测试', async function() {
      const times = [];
      const duration = 10000; // 10秒
      const interval = 500; // 每500ms一个请求
      const startTime = Date.now();
      
      console.log('开始短时间性能监控...');
      
      while (Date.now() - startTime < duration) {
        const reqStart = Date.now();
        try {
          await axios.get(`${BASE_URL}/health`);
          times.push(Date.now() - reqStart);
        } catch (error) {
          times.push(Date.now() - reqStart);
        }
        
        await new Promise(resolve => setTimeout(resolve, interval));
      }
      
      const avg = times.reduce((a, b) => a + b, 0) / times.length;
      const min = Math.min(...times);
      const max = Math.max(...times);
      
      console.log('短时间监控结果:', { count: times.length, avg: Math.round(avg), min, max });
      
      // 验证性能稳定性
      expect(avg).to.be.lessThan(1000);
      expect(times.length).to.be.at.least(15); // 至少15个请求
      testStats.recordTestResult(avg < 1000 && times.length >= 15);
    });
  });

  after(function() {
    testStats.saveStats();
  });
}); 
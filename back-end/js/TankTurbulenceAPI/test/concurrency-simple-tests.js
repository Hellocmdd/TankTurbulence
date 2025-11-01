const axios = require('axios');
const { expect } = require('chai');
const TestStats = require('./test-stats');

const BASE_URL = 'http://localhost:3000';
const testStats = new TestStats();

describe('简化并发测试', function() {
  this.timeout(30000);

  before(function() {
    testStats.recordTestStart();
  });

  describe('小规模并发测试', function() {
    it('应该能够处理10个并发分数提交', async function() {
      const requests = [];
      
      // 创建10个并发请求
      for (let i = 0; i < 10; i++) {
        requests.push(async () => {
          try {
            const response = await axios.post(`${BASE_URL}/scores`, {
              userId: `simple_concurrent_user_${i}_${Date.now()}`,
              score: Math.floor(Math.random() * 1000)
            });
            return { success: true, status: response.status };
          } catch (error) {
            return { success: false, error: error.message };
          }
        });
      }

      const results = await Promise.allSettled(requests.map(req => req()));
      
      // 统计结果
      const successful = results.filter(r => r.status === 'fulfilled' && r.value.success).length;
      const failed = results.length - successful;
      
      console.log(`简化并发提交结果: 成功 ${successful}, 失败 ${failed}`);
      
      // 验证大部分请求成功
      expect(successful).to.be.at.least(results.length * 0.8); // 80%成功率
      testStats.recordTestResult(successful >= results.length * 0.8);
    });

    it('应该能够处理10个并发排行榜查询', async function() {
      const requests = [];
      
      // 创建10个并发查询请求
      for (let i = 0; i < 10; i++) {
        requests.push(async () => {
          try {
            const response = await axios.get(`${BASE_URL}/leaderboard?limit=5`);
            return { success: true, status: response.status };
          } catch (error) {
            return { success: false, error: error.message };
          }
        });
      }

      const results = await Promise.allSettled(requests.map(req => req()));
      
      const successful = results.filter(r => r.status === 'fulfilled' && r.value.success).length;
      const failed = results.length - successful;
      
      console.log(`简化并发查询结果: 成功 ${successful}, 失败 ${failed}`);
      
      // 验证查询性能
      expect(successful).to.be.at.least(results.length * 0.9); // 90%成功率
      testStats.recordTestResult(successful >= results.length * 0.9);
    });

    it('应该能够处理混合读写并发操作', async function() {
      const requests = [];
      
      // 混合读写操作
      for (let i = 0; i < 5; i++) {
        // 写操作
        requests.push(async () => {
          try {
            const response = await axios.post(`${BASE_URL}/scores`, {
              userId: `mixed_user_${i}_${Date.now()}`,
              score: Math.floor(Math.random() * 1000)
            });
            return { success: true, status: response.status, type: 'write' };
          } catch (error) {
            return { success: false, error: error.message, type: 'write' };
          }
        });
        
        // 读操作
        requests.push(async () => {
          try {
            const response = await axios.get(`${BASE_URL}/leaderboard?limit=3`);
            return { success: true, status: response.status, type: 'read' };
          } catch (error) {
            return { success: false, error: error.message, type: 'read' };
          }
        });
      }

      const results = await Promise.allSettled(requests.map(req => req()));
      
      const successful = results.filter(r => r.status === 'fulfilled' && r.value.success).length;
      const writeOps = results.filter(r => r.status === 'fulfilled' && r.value.type === 'write').length;
      const readOps = results.filter(r => r.status === 'fulfilled' && r.value.type === 'read').length;
      
      console.log(`混合操作结果: 成功 ${successful}, 写操作 ${writeOps}, 读操作 ${readOps}`);
      
      // 验证混合操作性能
      expect(successful).to.be.at.least(results.length * 0.8); // 80%成功率
      testStats.recordTestResult(successful >= results.length * 0.8);
    });
  });

  describe('性能监控', function() {
    it('应该监控并发操作的响应时间', async function() {
      const times = [];
      const requests = [];
      
      // 创建5个并发请求
      for (let i = 0; i < 5; i++) {
        requests.push(async () => {
          const start = Date.now();
          try {
            await axios.get(`${BASE_URL}/health`);
            const duration = Date.now() - start;
            times.push(duration);
            return { success: true, duration };
          } catch (error) {
            const duration = Date.now() - start;
            times.push(duration);
            return { success: false, duration, error: error.message };
          }
        });
      }

      const results = await Promise.allSettled(requests.map(req => req()));
      
      const successful = results.filter(r => r.status === 'fulfilled' && r.value.success).length;
      const avgTime = times.reduce((a, b) => a + b, 0) / times.length;
      const maxTime = Math.max(...times);
      const minTime = Math.min(...times);
      
      console.log(`并发性能统计: 成功 ${successful}/5, 平均时间 ${avgTime.toFixed(2)}ms, 最大时间 ${maxTime}ms, 最小时间 ${minTime}ms`);
      
      // 验证性能
      expect(successful).to.be.at.least(4); // 至少80%成功
      expect(avgTime).to.be.lessThan(1000); // 平均响应时间小于1秒
      testStats.recordTestResult(successful >= 4 && avgTime < 1000);
    });
  });

  after(function() {
    testStats.saveStats();
  });
}); 
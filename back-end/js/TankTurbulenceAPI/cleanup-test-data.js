#!/usr/bin/env node

const redis = require('redis');

console.log('�� 测试数据清理脚本启动...');

// ==== 配置区 ====
// 支持通过命令行参数 --clear-all 或环境变量 CLEAR_ALL 控制
const CLEAR_ALL = process.env.CLEAR_ALL === 'true' || process.argv.includes('--clear-all');
// 需要批量清理的测试用户前缀
const TEST_PREFIXES = [
  'test_', 'testUser', 'bulkUser', 'concurrentUser', 'perf_test_user',
  'simple_concurrent_user', 'rank_test', 'mixed_user', 'zeroScoreUser',
  'minScoreUser', 'extreme_min', 'extreme_max', 'extreme_zero', 'bigScoreUser'
];
const REDIS_KEY = 'leaderboard';
const MAX_REDIS_RETRY = 3;

async function connectRedisWithRetry() {
  let lastErr;
  for (let i = 0; i < MAX_REDIS_RETRY; i++) {
    try {
      const client = redis.createClient();
      await client.connect();
      return client;
    } catch (err) {
      lastErr = err;
      console.error(`Redis连接失败，重试${i+1}/${MAX_REDIS_RETRY}...`, err.message);
      await new Promise(r => setTimeout(r, 1000));
    }
  }
  throw lastErr;
}

async function cleanupTestData() {
  let client;
  try {
    client = await connectRedisWithRetry();
    console.log('✅ Redis连接成功');
    const allUsers = await client.zRange(REDIS_KEY, 0, -1);
    console.log(`📊 当前排行榜用户数: ${allUsers.length}`);
    if (CLEAR_ALL) {
      await client.del(REDIS_KEY);
      console.log('🧹 已一键清空排行榜!');
    } else {
      const testUsers = allUsers.filter(user => TEST_PREFIXES.some(prefix => user.startsWith(prefix)));
      console.log(`🧪 发现测试用户: ${testUsers.length}个`);
      if (testUsers.length > 0) {
        console.log('🗑️ 开始清理测试用户...');
        for (const userId of testUsers) {
          await client.zRem(REDIS_KEY, userId);
          await client.del(`user:${userId}`);
          console.log(`✅ 已清理用户: ${userId}`);
        }
        console.log(`🎉 成功清理 ${testUsers.length} 个测试用户`);
      } else {
        console.log('ℹ️ 没有发现测试用户，无需清理');
      }
    }
    // 校验排行榜是否干净
    const remainingUsers = await client.zRange(REDIS_KEY, 0, -1);
    console.log(`📊 清理后排行榜用户数: ${remainingUsers.length}`);
    if (CLEAR_ALL && remainingUsers.length > 0) {
      console.error('❌ 清空排行榜后仍有残留用户，请检查！', remainingUsers.slice(0, 10));
      process.exit(1);
    }
    if (!CLEAR_ALL && remainingUsers.some(u => TEST_PREFIXES.some(p => u.startsWith(p)))) {
      console.error('❌ 清理后仍有测试用户残留，请检查！', remainingUsers.filter(u => TEST_PREFIXES.some(p => u.startsWith(p))));
      process.exit(1);
    }
    if (remainingUsers.length > 0) {
      const topUsers = remainingUsers.slice(0, 10);
      console.log('🏆 前10个用户:', topUsers);
    }
  } catch (error) {
    console.error('❌ 清理过程中出错:', error);
    process.exit(1);
  } finally {
    if (client) {
      await client.quit();
      console.log('🔌 Redis连接已关闭');
    }
  }
}

// 错误处理
process.on('unhandledRejection', (reason) => {
  console.error('未处理的Promise拒绝:', reason);
  process.exit(1);
});

process.on('uncaughtException', (error) => {
  console.error('未捕获的异常:', error);
  process.exit(1);
});

cleanupTestData().then(() => {
  console.log('✅ 测试数据清理完成');
  process.exit(0);
}).catch((error) => {
  console.error('❌ 测试数据清理失败:', error);
  process.exit(1);
}); 
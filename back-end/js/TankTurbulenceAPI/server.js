console.log("File executed!");

const express = require('express');
const redis = require('redis');

const app = express();
app.use(express.json());

const client = redis.createClient();
client.on('error', (err) => console.log('Redis Client Error', err));

async function startServer() {
  try {
    console.log("Connecting to Redis...");
    await client.connect();
    console.log('Redis connected successfully');

    // 添加在接口实现之前
app.get('/health', (req, res) => {
  if (client.isOpen) {
    res.json({ status: 'OK', redis: 'connected' });
  } else {
    res.json({ status: 'WARNING', redis: 'not connected' });
  }
});
    
    // ------------ 接口实现 ------------
    // [保持你的POST和GET接口代码]
    // 1. 提交分数接口
app.post('/scores', async (req, res) => {
    const { userId, score } = req.body;
    
    // 更健壮的验证
    if (typeof userId !== 'string' || userId.trim() === '') {
    return res.status(400).json({ error: "Invalid userId" });
    }
  
    if (typeof score !== 'number' || isNaN(score)) {
    return res.status(400).json({ error: "Score must be a valid number" });
    }

    try {
        // 存储分数（使用有序集合，分数作为排序值）
        await client.zAdd('leaderboard', [
            { score: score, value: userId }
        ]);
        
        // 更新用户最新分数（Hash存储额外信息）
        await client.hSet(`user:${userId}`, 'lastScore', score, 'timestamp', Date.now());
        
        res.status(200).json({ message: "Score submitted successfully" });
    } catch (err) {
        console.error('Error submitting score:', err); // 添加这行以记录错误
        res.status(500).json({ error: "Internal server error" });
    }
});

// 2. 查询排行榜接口
app.get('/leaderboard', async (req, res) => {
  if (!client.isOpen) {
    try {
      await client.connect();
    } catch (connErr) {
      console.error('Redis connection failed:', connErr);
      return res.status(500).json({ 
        error: "Redis connection failed",
        details: connErr.message 
      });
    }
  }

  // 修复1: 支持多种参数名称和大小写
  const userId = req.query.userId || req.query.userID || req.query.id;
  let limit = req.query.limit ? parseInt(req.query.limit) : 100;
  
  if (isNaN(limit) || limit < 1) limit = 100;
  if (limit > 1000) limit = 1000;

  try {
    // 修复2: 使用兼容性更好的 ZREVRANGE 命令
    const leaderboard = await client.sendCommand([
      'ZREVRANGE',  // 使用 ZREVRANGE 代替 ZRANGE+REV
      'leaderboard',
      '0',
      (limit - 1).toString(),
      'WITHSCORES'
    ]);

    const formatted = [];
    for (let i = 0; i < leaderboard.length; i += 2) {
      formatted.push({
        userId: leaderboard[i],
        score: parseInt(leaderboard[i+1]),
        rank: Math.floor(i/2) + 1
      });
    }

    let userRank = null;
    // 修复3: 添加更严格的 userId 验证
    if (userId && typeof userId === 'string' && userId.trim() !== '') {
      try {
        // 修复4: 使用更安全的命令执行方式
        const rank = await client.zRevRank('leaderboard', userId);
        const score = rank !== null 
          ? await client.zScore('leaderboard', userId)
          : null;

        userRank = rank === null 
          ? { userId, message: "User not found" }
          : {
              userId,
              score: score ? parseInt(score) : 0,
              rank: rank + 1
            };
      } catch (userErr) {
        console.error(`User rank error for ${userId}:`, userErr);
        userRank = { 
          userId, 
          error: "Rank lookup failed",
          details: userErr.message
        };
      }
    }

    res.json({ 
      leaderboard: formatted,
      currentUser: userRank
    });
    
  } catch (err) {
    console.error('Leaderboard API error:', {
      error: err.message,
      stack: err.stack,
      query: req.query
    });
    
    res.status(500).json({ 
      error: "Internal server error",
      details: err.message
    });
  }
});
  // ============= 添加测试支持接口 =============
    if (process.env.NODE_ENV !== 'production') {
      app.post('/cleanup-test-data', async (req, res) => {
        const { userId } = req.body;
        
        if (!userId || !userId.startsWith('test_')) {
          return res.status(400).json({ error: "Invalid test user ID" });
        }
        
        try {
          await client.zRem('leaderboard', userId);
          await client.del(`user:${userId}`);
          res.json({ message: `Test data for ${userId} cleaned` });
        } catch (err) {
          console.error('Cleanup error:', err);
          res.status(500).json({ error: "Cleanup failed" });
        }
      });
      
      app.post('/generate-test-data', async (req, res) => {
        const { count = 10 } = req.body;
        
        try {
          for (let i = 0; i < count; i++) {
            const userId = `test_${Date.now()}_${i}`;
            const score = Math.floor(Math.random() * 1000);
            
            await client.zAdd('leaderboard', [{ score, value: userId }]);
            await client.hSet(`user:${userId}`, 'lastScore', score, 'timestamp', Date.now());
          }
          
          res.json({ message: `${count} test users created` });
        } catch (err) {
          console.error('Test data generation error:', err);
          res.status(500).json({ error: "Data generation failed" });
        }
      });
    }
    // ============= 结束测试接口添加 =============
    
    // 启动服务器
    const PORT = 3000;
    app.listen(PORT, () => {
      console.log(`Server running on port ${PORT}`);
    });
  } catch (err) {
    console.error('Failed to start server:', err);
    
    // 即使 Redis 连接失败，也启动服务器（但功能受限）
    const PORT = 3000;
    app.listen(PORT, () => {
      console.log(`Server running on port ${PORT} (without Redis)`);
    });
  }
}

startServer();

module.exports = app;
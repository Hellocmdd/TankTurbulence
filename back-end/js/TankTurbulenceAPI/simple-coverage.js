#!/usr/bin/env node

const { spawn } = require('child_process');
const fs = require('fs');
const path = require('path');
const net = require('net');

console.log('🧪 简单覆盖率测试启动...');

function waitForPort(port, timeoutMs = 10000) {
  return new Promise((resolve, reject) => {
    const start = Date.now();
    function tryConnect() {
      const socket = net.createConnection(port, '127.0.0.1');
      socket.on('connect', () => {
        socket.end();
        resolve();
      });
      socket.on('error', () => {
        if (Date.now() - start > timeoutMs) {
          reject(new Error(`端口${port}在${timeoutMs}ms内未监听`));
        } else {
          setTimeout(tryConnect, 500);
        }
      });
    }
    tryConnect();
  });
}

async function runSimpleCoverage() {
  return new Promise((resolve) => {
    console.log('📊 运行简单覆盖率测试...');
    // 直接用 nyc 跑 mocha
    const child = spawn('npx', [
      'nyc',
      '--reporter=html',
      '--reporter=text',
      'mocha',
      'test/api.test.js',
      '--timeout', '30000'
    ], {
      stdio: 'inherit',
      cwd: __dirname,
      env: { ...process.env, NODE_ENV: 'test' }
    });
    child.on('close', (code) => {
      resolve(code === 0);
    });
    child.on('error', (error) => {
      console.error('❌ 覆盖率测试进程启动失败:', error);
      resolve(false);
    });
  });
}

async function checkCoverageData() {
  const coverageDir = path.join(__dirname, 'coverage');
  const summaryFile = path.join(coverageDir, 'coverage-summary.json');
  
  if (fs.existsSync(summaryFile)) {
    try {
      const summary = JSON.parse(fs.readFileSync(summaryFile, 'utf8'));
      console.log('📊 覆盖率数据:');
      
      // 查找server.js的覆盖率
      const serverCoverage = summary['server.js'];
      if (serverCoverage) {
        console.log('✅ 找到server.js覆盖率数据:');
        console.log(`  行覆盖率: ${serverCoverage.lines.pct}%`);
        console.log(`  函数覆盖率: ${serverCoverage.functions.pct}%`);
        console.log(`  分支覆盖率: ${serverCoverage.branches.pct}%`);
        console.log(`  语句覆盖率: ${serverCoverage.statements.pct}%`);
        
        return true;
      } else {
        console.log('❌ 未找到server.js的覆盖率数据');
        console.log('📋 可用的覆盖率文件:', Object.keys(summary));
        return false;
      }
    } catch (error) {
      console.log('❌ 读取覆盖率文件失败:', error.message);
      return false;
    }
  } else {
    console.log('❌ 覆盖率文件不存在');
    return false;
  }
}

async function main() {
  console.log('🚀 开始简单覆盖率测试...');
  
  // 清理之前的覆盖率文件
  const coverageDir = path.join(__dirname, 'coverage');
  const nycOutputDir = path.join(__dirname, '.nyc_output');
  
  if (fs.existsSync(coverageDir)) {
    fs.rmSync(coverageDir, { recursive: true, force: true });
    console.log('🧹 清理旧的覆盖率目录');
  }
  
  if (fs.existsSync(nycOutputDir)) {
    fs.rmSync(nycOutputDir, { recursive: true, force: true });
    console.log('🧹 清理旧的nyc输出目录');
  }
  
  // 运行简单覆盖率测试
  const success = await runSimpleCoverage();
  
  if (success) {
    // 检查覆盖率数据
    const hasCoverage = await checkCoverageData();
    
    if (hasCoverage) {
      console.log('🎉 简单覆盖率测试成功！');
      process.exit(0);
    } else {
      console.log('⚠️ 覆盖率测试通过但没有server.js数据');
      process.exit(0);
    }
  } else {
    console.log('❌ 简单覆盖率测试失败');
    process.exit(1);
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

main(); 
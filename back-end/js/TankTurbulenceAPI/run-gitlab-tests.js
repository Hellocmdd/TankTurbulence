#!/usr/bin/env node

const { spawn } = require('child_process');
const path = require('path');
const fs = require('fs');

console.log('🚀 GitLab CI 测试启动');
console.log('📁 工作目录:', process.cwd());

// 测试配置（只负责测试，不生成报告）
const tests = [
  { name: '单元测试', command: 'NODE_OPTIONS="--max-old-space-size=256" npx mocha test/unit-tests.js --reporter mochawesome --reporter-options reportDir=test-results,reportFilename=unit-test-report', timeout: 8000 },
  { name: '集成测试', command: 'NODE_OPTIONS="--max-old-space-size=256" npx mocha test/integration-tests.js --reporter mochawesome --reporter-options reportDir=test-results,reportFilename=integration-test-report', timeout: 12000 },
  { name: '功能测试', command: 'NODE_OPTIONS="--max-old-space-size=256" npx mocha test/functional-tests.js --reporter mochawesome --reporter-options reportDir=test-results,reportFilename=functional-test-report', timeout: 15000 },
  { name: '并发测试', command: 'NODE_OPTIONS="--max-old-space-size=256" npx mocha test/concurrency-simple-tests.js --reporter mochawesome --reporter-options reportDir=test-results,reportFilename=concurrency-test-report', timeout: 20000 },
  { name: '性能测试', command: 'NODE_OPTIONS="--max-old-space-size=256" npx mocha test/performance-simple-tests.js --reporter mochawesome --reporter-options reportDir=test-results,reportFilename=performance-test-report', timeout: 30000 }
];

// 运行测试
async function runTest(test) {
  return new Promise((resolve) => {
    console.log(`\n🔧 运行 ${test.name}...`);
    
    const child = spawn('bash', ['-c', test.command], {
      stdio: 'inherit',
      timeout: test.timeout
    });

    child.on('close', (code) => {
      if (code === 0) {
        console.log(`✅ ${test.name} 通过`);
        resolve(true);
      } else {
        console.log(`❌ ${test.name} 失败 (退出码: ${code})`);
        resolve(false);
      }
    });

    child.on('error', (error) => {
      console.log(`💥 ${test.name} 执行错误: ${error.message}`);
      resolve(false);
    });

    child.on('timeout', () => {
      console.log(`⏰ ${test.name} 超时`);
      child.kill('SIGTERM');
      resolve(false);
    });
  });
}

// 主函数
async function main() {
  const results = [];
  
  for (const test of tests) {
    const success = await runTest(test);
    results.push({ name: test.name, success });
    
    // 测试间隔
    await new Promise(resolve => setTimeout(resolve, 1000));
  }
  
  // 统计结果
  const passed = results.filter(r => r.success).length;
  const failed = results.length - passed;
  
  console.log('\n📊 测试结果汇总:');
  console.log(`✅ 通过: ${passed}/${results.length}`);
  console.log(`❌ 失败: ${failed}/${results.length}`);
  console.log(`📈 成功率: ${((passed / results.length) * 100).toFixed(1)}%`);
  
  // 显示失败的测试
  const failedTests = results.filter(r => !r.success);
  if (failedTests.length > 0) {
    console.log('\n❌ 失败的测试:');
    failedTests.forEach(test => {
      console.log(`  - ${test.name}`);
    });
  }
  
  // 退出码
  const exitCode = failed > 0 ? 1 : 0;
  console.log(`\n🏁 GitLab CI测试完成，退出码: ${exitCode}`);
  process.exit(exitCode);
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
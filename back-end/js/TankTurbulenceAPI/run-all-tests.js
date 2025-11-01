const { spawn } = require('child_process');
const path = require('path');
const fs = require('fs');
const TestStats = require('./test/test-stats');

// 测试文件列表
const testFiles = [
  'test/unit-tests.js',
  'test/integration-tests.js', 
  'test/functional-tests.js',
  'test/concurrency-tests.js',
  'test/api-performance-tests.js',
  'test/api.test.js' // 原有的API测试
];

// 测试类型配置
const testConfigs = {
  unit: { files: ['test/unit-tests.js'], timeout: 8000 },
  integration: { files: ['test/integration-tests.js'], timeout: 12000 },
  functional: { files: ['test/functional-tests.js'], timeout: 15000 },
  concurrency: { files: ['test/concurrency-tests.js'], timeout: 20000 },
  performance: { files: ['test/api-performance-tests.js'], timeout: 30000 },
  api: { files: ['test/api.test.js'], timeout: 12000 },
  all: { files: testFiles, timeout: 60000 }
};

// 检查依赖是否安装
function checkDependencies() {
  const requiredDeps = ['axios', 'chai', 'mocha'];
  const missingDeps = [];
  
  for (const dep of requiredDeps) {
    try {
      require(dep);
    } catch (error) {
      missingDeps.push(dep);
    }
  }
  
  if (missingDeps.length > 0) {
    console.log('⚠️  警告: 以下依赖未安装:');
    missingDeps.forEach(dep => console.log(`  - ${dep}`));
    console.log('   请运行: npm install');
    return false;
  }
  
  return true;
}

// 检查文件是否存在
function checkTestFiles(files) {
  const existingFiles = [];
  const missingFiles = [];
  
  for (const file of files) {
    if (fs.existsSync(file)) {
      existingFiles.push(file);
    } else {
      missingFiles.push(file);
    }
  }
  
  if (missingFiles.length > 0) {
    console.log('⚠️  警告: 以下测试文件不存在:');
    missingFiles.forEach(file => console.log(`  - ${file}`));
  }
  
  return existingFiles;
}

// 运行单个测试文件
function runTestFile(testFile, timeout = 10000) {
  return new Promise((resolve, reject) => {
    console.log(`\n🚀 运行测试: ${testFile}`);
    
    // 检查文件是否存在
    if (!fs.existsSync(testFile)) {
      console.log(`❌ 测试文件不存在: ${testFile}`);
      resolve({ success: false, error: 'File not found', code: 1 });
      return;
    }
    
    const mocha = spawn('npx', ['mocha', testFile, '--timeout', timeout.toString()], {
      stdio: 'pipe',
      shell: true
    });

    let output = '';
    let errorOutput = '';

    mocha.stdout.on('data', (data) => {
      output += data.toString();
      process.stdout.write(data);
    });

    mocha.stderr.on('data', (data) => {
      errorOutput += data.toString();
      process.stderr.write(data);
    });

    mocha.on('close', (code) => {
      if (code === 0) {
        console.log(`✅ ${testFile} 测试通过`);
        resolve({ success: true, output, errorOutput });
      } else {
        console.log(`❌ ${testFile} 测试失败 (退出码: ${code})`);
        resolve({ success: false, output, errorOutput, code });
      }
    });

    mocha.on('error', (error) => {
      console.log(`💥 ${testFile} 测试执行错误:`, error.message);
      resolve({ success: false, error: error.message, code: 1 });
    });
  });
}

// 运行指定类型的测试
async function runTestType(testType) {
  const config = testConfigs[testType];
  if (!config) {
    console.error(`❌ 未知的测试类型: ${testType}`);
    console.log('可用的测试类型:', Object.keys(testConfigs).join(', '));
    return;
  }

  console.log(`\n📋 开始运行 ${testType} 测试`);
  console.log(`⏱️  超时设置: ${config.timeout}ms`);
  console.log(`📁 测试文件: ${config.files.join(', ')}`);

  // 检查文件是否存在
  const existingFiles = checkTestFiles(config.files);
  if (existingFiles.length === 0) {
    console.log('❌ 没有找到任何测试文件');
    return { results: [], passed: 0, failed: 0, duration: 0 };
  }

  const results = [];
  const startTime = Date.now();

  for (const testFile of existingFiles) {
    try {
      const result = await runTestFile(testFile, config.timeout);
      results.push({ file: testFile, ...result });
    } catch (error) {
      results.push({ file: testFile, success: false, error: error.message });
    }
  }

  const endTime = Date.now();
  const duration = endTime - startTime;

  // 统计结果
  const passed = results.filter(r => r.success).length;
  const failed = results.length - passed;

  console.log(`\n📊 ${testType} 测试结果汇总:`);
  console.log(`⏱️  总耗时: ${duration}ms`);
  console.log(`✅ 通过: ${passed}`);
  console.log(`❌ 失败: ${failed}`);
  console.log(`📈 成功率: ${((passed / results.length) * 100).toFixed(1)}%`);

  // 显示失败的测试
  const failedTests = results.filter(r => !r.success);
  if (failedTests.length > 0) {
    console.log('\n❌ 失败的测试:');
    failedTests.forEach(test => {
      console.log(`  - ${test.file}`);
      if (test.error) console.log(`    错误: ${test.error}`);
      if (test.code) console.log(`    退出码: ${test.code}`);
    });
  }

  return { results, passed, failed, duration };
}

// 生成测试报告
function generateTestReport(testResults) {
  try {
    const testStats = new TestStats();
    
    console.log('\n📊 生成测试统计报告...');
    
    // 生成HTML报告
    const reportPath = testStats.generateHtmlReport();
    
    console.log(`📄 测试报告已生成: ${reportPath}`);
    console.log(`🌐 在浏览器中打开: file://${path.resolve(reportPath)}`);
    
    return reportPath;
  } catch (error) {
    console.log('⚠️  生成报告失败:', error.message);
    return null;
  }
}

// 检查服务器状态
async function checkServerStatus() {
  try {
    // 检查axios是否可用
    let axios;
    try {
      axios = require('axios');
    } catch (error) {
      console.log('⚠️  警告: axios未安装，跳过服务器检查');
      return false;
    }
    
    const response = await axios.get('http://localhost:3000/health', { timeout: 5000 });
    console.log('✅ 服务器运行正常');
    return true;
  } catch (error) {
    console.log('⚠️  警告: 无法连接到服务器 (http://localhost:3000)');
    console.log('   请确保服务器正在运行: npm start');
    console.log('   继续运行测试...\n');
    return false;
  }
}

// 主函数
async function main() {
  const args = process.argv.slice(2);
  const testType = args[0] || 'all';

  console.log('🧪 Tank Turbulence API 测试套件');
  console.log('================================');

  try {
    // 检查依赖是否安装
    console.log('🔍 检查依赖...');
    if (!checkDependencies()) {
      console.log('❌ 依赖检查失败，请先安装依赖');
      process.exit(1);
    }
    
    // 检查服务器是否运行
    console.log('🔍 检查服务器状态...');
    await checkServerStatus();

    // 运行测试
    const testResults = await runTestType(testType);
    
    if (testResults) {
      // 生成报告
      const reportPath = generateTestReport(testResults);
      
      // 最终总结
      console.log('\n🎯 测试完成总结:');
      console.log(`📊 总测试文件: ${testResults.results.length}`);
      console.log(`✅ 通过: ${testResults.passed}`);
      console.log(`❌ 失败: ${testResults.failed}`);
      console.log(`⏱️  总耗时: ${testResults.duration}ms`);
      console.log(`📈 成功率: ${((testResults.passed / testResults.results.length) * 100).toFixed(1)}%`);
      
      if (testResults.failed === 0) {
        console.log('\n🎉 所有测试通过！');
      } else {
        console.log('\n⚠️  有测试失败，请检查上述错误信息');
        process.exit(1);
      }
    }
  } catch (error) {
    console.error('💥 测试执行过程中发生错误:', error.message);
    process.exit(1);
  }
}

// 显示帮助信息
function showHelp() {
  console.log(`
🧪 Tank Turbulence API 测试套件

用法: node run-all-tests.js [测试类型]

可用的测试类型:
  unit          - 单元测试
  integration   - 集成测试  
  functional    - 功能测试
  concurrency   - 并发测试
  performance   - 性能测试
  api           - API接口测试
  all           - 所有测试 (默认)

示例:
  node run-all-tests.js unit
  node run-all-tests.js all
  node run-all-tests.js performance

注意事项:
  - 确保服务器正在运行 (npm start)
  - 确保Redis服务可用
  - 某些测试可能需要较长时间
  `);
}

// 检查命令行参数
if (process.argv.includes('--help') || process.argv.includes('-h')) {
  showHelp();
  process.exit(0);
}

// 运行主函数
main().catch(error => {
  console.error('💥 程序执行失败:', error);
  process.exit(1);
}); 
#!/usr/bin/env node

const { spawn } = require('child_process');
const fs = require('fs');
const path = require('path');

console.log('📊 开始覆盖率测试...');

// 确保coverage目录存在
if (!fs.existsSync('coverage')) {
  fs.mkdirSync('coverage');
}

// 启动服务器进行覆盖率测试
async function runCoverageTest() {
  return new Promise((resolve) => {
    console.log('🚀 启动服务器进行覆盖率测试...');
    
    // 使用nyc启动服务器并运行测试
    const child = spawn('npx', [
      'nyc',
      '--reporter=json-summary',
      '--reporter=text',
      '--reporter=html',
      '--require', './server.js',  // 使用正确的相对路径
      'mocha',
      'test/*.js',
      '--timeout', '30000'
    ], {
      stdio: 'inherit',
      env: { ...process.env, NODE_ENV: 'test' }
    });

    child.on('close', (code) => {
      if (code === 0) {
        console.log('✅ 覆盖率测试完成');
        resolve(true);
      } else {
        console.log(`❌ 覆盖率测试失败 (退出码: ${code})`);
        resolve(false);
      }
    });

    child.on('error', (error) => {
      console.log(`💥 覆盖率测试执行错误: ${error.message}`);
      resolve(false);
    });
  });
}

// 验证覆盖率数据
function validateCoverage() {
  const coverageFile = 'coverage/coverage-summary.json';
  
  if (!fs.existsSync(coverageFile)) {
    console.log('❌ 覆盖率文件不存在');
    return false;
  }

  try {
    const coverageData = JSON.parse(fs.readFileSync(coverageFile, 'utf8'));
    const total = coverageData.total;
    
    console.log('\n📊 覆盖率统计:');
    console.log(`语句覆盖率: ${total.statements.pct}%`);
    console.log(`分支覆盖率: ${total.branches.pct}%`);
    console.log(`函数覆盖率: ${total.functions.pct}%`);
    console.log(`行覆盖率: ${total.lines.pct}%`);
    
    // 检查是否有真实的覆盖率数据
    if (total.statements.total === 0) {
      console.log('⚠️  警告: 没有检测到任何语句，覆盖率可能不正确');
      return false;
    }
    
    return true;
  } catch (error) {
    console.log('❌ 读取覆盖率文件失败:', error.message);
    return false;
  }
}

// 生成覆盖率报告
function generateCoverageReport() {
  const coverageFile = 'coverage/coverage-summary.json';
  
  if (!fs.existsSync(coverageFile)) {
    console.log('❌ 覆盖率文件不存在，无法生成报告');
    return;
  }

  try {
    const coverageData = JSON.parse(fs.readFileSync(coverageFile, 'utf8'));
    const total = coverageData.total;
    
    const html = `
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>代码覆盖率报告</title>
    <style>
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            margin: 0;
            padding: 20px;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
        }
        .container {
            max-width: 800px;
            margin: 0 auto;
            background: white;
            border-radius: 15px;
            box-shadow: 0 20px 40px rgba(0,0,0,0.1);
            overflow: hidden;
        }
        .header {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            padding: 30px;
            text-align: center;
        }
        .header h1 {
            margin: 0;
            font-size: 2.5em;
            font-weight: 300;
        }
        .content {
            padding: 30px;
        }
        .coverage-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }
        .coverage-card {
            background: #f8f9fa;
            border-radius: 10px;
            padding: 20px;
            text-align: center;
            box-shadow: 0 5px 15px rgba(0,0,0,0.08);
        }
        .coverage-number {
            font-size: 2.5em;
            font-weight: bold;
            color: #28a745;
            margin-bottom: 10px;
        }
        .coverage-label {
            color: #666;
            font-weight: bold;
        }
        .summary {
            background: #e9ecef;
            border-radius: 10px;
            padding: 20px;
            margin-top: 20px;
        }
        .summary h3 {
            margin-top: 0;
            color: #495057;
        }
        .summary p {
            margin: 10px 0;
            color: #6c757d;
        }
        .timestamp {
            text-align: center;
            color: #666;
            margin-top: 30px;
            padding-top: 20px;
            border-top: 1px solid #dee2e6;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>📊 代码覆盖率报告</h1>
            <p>坦克大战API代码覆盖率统计</p>
        </div>
        
        <div class="content">
            <div class="coverage-grid">
                <div class="coverage-card">
                    <div class="coverage-number">${total.statements.pct}%</div>
                    <div class="coverage-label">语句覆盖率</div>
                </div>
                <div class="coverage-card">
                    <div class="coverage-number">${total.branches.pct}%</div>
                    <div class="coverage-label">分支覆盖率</div>
                </div>
                <div class="coverage-card">
                    <div class="coverage-number">${total.functions.pct}%</div>
                    <div class="coverage-label">函数覆盖率</div>
                </div>
                <div class="coverage-card">
                    <div class="coverage-number">${total.lines.pct}%</div>
                    <div class="coverage-label">行覆盖率</div>
                </div>
            </div>
            
            <div class="summary">
                <h3>📋 覆盖率摘要</h3>
                <p><strong>总语句数:</strong> ${total.statements.total} | <strong>已覆盖:</strong> ${total.statements.covered}</p>
                <p><strong>总分支数:</strong> ${total.branches.total} | <strong>已覆盖:</strong> ${total.branches.covered}</p>
                <p><strong>总函数数:</strong> ${total.functions.total} | <strong>已覆盖:</strong> ${total.functions.covered}</p>
                <p><strong>总行数:</strong> ${total.lines.total} | <strong>已覆盖:</strong> ${total.lines.covered}</p>
            </div>
        </div>
        
        <div class="timestamp">
            报告生成时间: ${new Date().toLocaleString()}
        </div>
    </div>
</body>
</html>`;

    fs.writeFileSync('coverage/index.html', html);
    console.log('✅ 覆盖率HTML报告已生成: coverage/index.html');
    
  } catch (error) {
    console.log('❌ 生成覆盖率报告失败:', error.message);
  }
}

// 主函数
async function main() {
  console.log('🔧 开始覆盖率测试流程...\n');
  
  const success = await runCoverageTest();
  
  if (success) {
    const valid = validateCoverage();
    if (valid) {
      generateCoverageReport();
      console.log('\n🎉 覆盖率测试完成！');
    } else {
      console.log('\n⚠️  覆盖率数据可能不准确');
    }
  } else {
    console.log('\n❌ 覆盖率测试失败');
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
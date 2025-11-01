#!/usr/bin/env node

const fs = require('fs');
const path = require('path');

console.log('📊 生成综合测试报告...');

// 读取所有测试报告
function readTestReport(filename) {
  try {
    const filePath = path.join('test-results', filename);
    if (fs.existsSync(filePath)) {
      const content = fs.readFileSync(filePath, 'utf8');
      return JSON.parse(content);
    }
    return null;
  } catch (error) {
    console.log(`⚠️  无法读取报告 ${filename}:`, error.message);
    return null;
  }
}

// 生成综合HTML报告
function generateComprehensiveReport() {
  const reports = [
    { name: 'API测试', file: 'test-report.json' },
    { name: '单元测试', file: 'unit-test-report.json' },
    { name: '集成测试', file: 'integration-test-report.json' },
    { name: '功能测试', file: 'functional-test-report.json' },
    { name: '并发测试', file: 'concurrency-test-report.json' },
    { name: '性能测试', file: 'performance-test-report.json' }
  ];

  let totalTests = 0;
  let totalPassed = 0;
  let totalFailed = 0;
  let totalDuration = 0;
  const testSuites = [];

  // 收集所有测试数据
  reports.forEach(report => {
    const data = readTestReport(report.file);
    if (data && data.stats) {
      const stats = data.stats;
      totalTests += stats.tests;
      totalPassed += stats.passes;
      totalFailed += stats.failures;
      totalDuration += stats.duration;

      testSuites.push({
        name: report.name,
        tests: stats.tests,
        passed: stats.passes,
        failed: stats.failures,
        duration: stats.duration,
        successRate: ((stats.passes / stats.tests) * 100).toFixed(1)
      });
    }
  });

  // 生成HTML报告
  const html = `
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>坦克大战API综合测试报告</title>
    <style>
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            margin: 0;
            padding: 20px;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
        }
        .container {
            max-width: 1200px;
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
        .header .subtitle {
            margin-top: 10px;
            opacity: 0.9;
            font-size: 1.1em;
        }
        .summary {
            padding: 30px;
            background: #f8f9fa;
            border-bottom: 1px solid #e9ecef;
        }
        .summary-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }
        .summary-card {
            background: white;
            padding: 20px;
            border-radius: 10px;
            text-align: center;
            box-shadow: 0 5px 15px rgba(0,0,0,0.08);
        }
        .summary-card .number {
            font-size: 2.5em;
            font-weight: bold;
            margin-bottom: 10px;
        }
        .summary-card .label {
            color: #6c757d;
            font-size: 0.9em;
            text-transform: uppercase;
            letter-spacing: 1px;
        }
        .total { color: #007bff; }
        .passed { color: #28a745; }
        .failed { color: #dc3545; }
        .duration { color: #ffc107; }
        .test-suites {
            padding: 30px;
        }
        .test-suites h2 {
            color: #333;
            margin-bottom: 20px;
            font-size: 1.8em;
        }
        .suite-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));
            gap: 20px;
        }
        .suite-card {
            background: white;
            border: 1px solid #e9ecef;
            border-radius: 10px;
            padding: 20px;
            box-shadow: 0 5px 15px rgba(0,0,0,0.08);
            transition: transform 0.2s;
        }
        .suite-card:hover {
            transform: translateY(-5px);
        }
        .suite-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 15px;
        }
        .suite-name {
            font-size: 1.2em;
            font-weight: bold;
            color: #333;
        }
        .suite-status {
            padding: 5px 12px;
            border-radius: 20px;
            font-size: 0.8em;
            font-weight: bold;
            text-transform: uppercase;
        }
        .status-passed {
            background: #d4edda;
            color: #155724;
        }
        .status-failed {
            background: #f8d7da;
            color: #721c24;
        }
        .suite-stats {
            display: grid;
            grid-template-columns: repeat(3, 1fr);
            gap: 10px;
            text-align: center;
        }
        .stat {
            padding: 10px;
            background: #f8f9fa;
            border-radius: 5px;
        }
        .stat .value {
            font-size: 1.2em;
            font-weight: bold;
            color: #333;
        }
        .stat .label {
            font-size: 0.8em;
            color: #6c757d;
            text-transform: uppercase;
        }
        .footer {
            padding: 20px 30px;
            background: #f8f9fa;
            text-align: center;
            color: #6c757d;
            border-top: 1px solid #e9ecef;
        }
        .success-rate {
            font-size: 3em;
            font-weight: bold;
            color: ${totalFailed === 0 ? '#28a745' : '#dc3545'};
            margin: 20px 0;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>🚀 坦克大战API测试报告</h1>
            <div class="subtitle">综合测试结果 - ${new Date().toLocaleString('zh-CN')}</div>
        </div>
        
        <div class="summary">
            <div class="success-rate">${totalTests > 0 ? ((totalPassed / totalTests) * 100).toFixed(1) : 0}%</div>
            <div class="summary-grid">
                <div class="summary-card">
                    <div class="number total">${totalTests}</div>
                    <div class="label">总测试数</div>
                </div>
                <div class="summary-card">
                    <div class="number passed">${totalPassed}</div>
                    <div class="label">通过测试</div>
                </div>
                <div class="summary-card">
                    <div class="number failed">${totalFailed}</div>
                    <div class="label">失败测试</div>
                </div>
                <div class="summary-card">
                    <div class="number duration">${(totalDuration / 1000).toFixed(1)}s</div>
                    <div class="label">总耗时</div>
                </div>
            </div>
        </div>
        
        <div class="test-suites">
            <h2>📋 测试套件详情</h2>
            <div class="suite-grid">
                ${testSuites.map(suite => `
                    <div class="suite-card">
                        <div class="suite-header">
                            <div class="suite-name">${suite.name}</div>
                            <div class="suite-status ${suite.failed === 0 ? 'status-passed' : 'status-failed'}">
                                ${suite.failed === 0 ? '通过' : '失败'}
                            </div>
                        </div>
                        <div class="suite-stats">
                            <div class="stat">
                                <div class="value">${suite.tests}</div>
                                <div class="label">测试数</div>
                            </div>
                            <div class="stat">
                                <div class="value">${suite.passed}</div>
                                <div class="label">通过</div>
                            </div>
                            <div class="stat">
                                <div class="value">${suite.duration}ms</div>
                                <div class="label">耗时</div>
                            </div>
                        </div>
                    </div>
                `).join('')}
            </div>
        </div>
        
        <div class="footer">
            <p>📊 报告生成时间: ${new Date().toLocaleString('zh-CN')}</p>
            <p>🎯 测试覆盖率: ${testSuites.length}/6 个测试套件</p>
        </div>
    </div>
</body>
</html>`;

  // 保存综合报告
  const reportPath = path.join('test-results', 'comprehensive-test-report.html');
  fs.writeFileSync(reportPath, html);
  
  console.log(`✅ 综合测试报告已生成: ${reportPath}`);
  console.log(`📊 总测试数: ${totalTests}`);
  console.log(`✅ 通过: ${totalPassed}`);
  console.log(`❌ 失败: ${totalFailed}`);
  console.log(`⏱️  总耗时: ${(totalDuration / 1000).toFixed(1)}s`);
  console.log(`📈 成功率: ${totalTests > 0 ? ((totalPassed / totalTests) * 100).toFixed(1) : 0}%`);
  
  return reportPath;
}

// 运行报告生成
generateComprehensiveReport(); 
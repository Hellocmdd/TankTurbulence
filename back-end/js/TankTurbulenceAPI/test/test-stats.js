const fs = require('fs');
const path = require('path');

class TestStats {
  constructor() {
    this.statsFile = path.join(__dirname, 'test-stats.json');
    this.stats = this.loadStats();
  }

  // 加载统计数据
  loadStats() {
    try {
      if (fs.existsSync(this.statsFile)) {
        const data = fs.readFileSync(this.statsFile, 'utf8');
        return JSON.parse(data);
      }
    } catch (error) {
      console.error('Error loading test stats:', error);
    }
    
    // 默认结构
    return {
      totalRuns: 0,
      totalTests: 0,
      passedTests: 0,
      failedTests: 0,
      dailyStats: {},
      apiStats: {
        '/health': { calls: 0, success: 0, failed: 0 },
        '/scores': { calls: 0, success: 0, failed: 0 },
        '/leaderboard': { calls: 0, success: 0, failed: 0 }
      },
      lastRun: null
    };
  }

  // 保存统计数据
  saveStats() {
    try {
      fs.writeFileSync(this.statsFile, JSON.stringify(this.stats, null, 2));
    } catch (error) {
      console.error('Error saving test stats:', error);
    }
  }

  // 记录测试开始
  recordTestStart() {
    const today = new Date().toISOString().split('T')[0];
    
    if (!this.stats.dailyStats[today]) {
      this.stats.dailyStats[today] = {
        runs: 0,
        tests: 0,
        passed: 0,
        failed: 0
      };
    }
    
    this.stats.dailyStats[today].runs++;
    this.stats.totalRuns++;
    this.stats.lastRun = new Date().toISOString();
  }

  // 记录API调用
  recordApiCall(endpoint, success = true) {
    if (!this.stats.apiStats[endpoint]) {
      this.stats.apiStats[endpoint] = { calls: 0, success: 0, failed: 0 };
    }
    
    this.stats.apiStats[endpoint].calls++;
    if (success) {
      this.stats.apiStats[endpoint].success++;
    } else {
      this.stats.apiStats[endpoint].failed++;
    }
  }

  // 记录测试结果
  recordTestResult(success = true) {
    const today = new Date().toISOString().split('T')[0];
    
    // 确保今天的统计数据存在
    if (!this.stats.dailyStats[today]) {
      this.stats.dailyStats[today] = {
        runs: 0,
        tests: 0,
        passed: 0,
        failed: 0
      };
    }
    
    this.stats.totalTests++;
    this.stats.dailyStats[today].tests++;
    
    if (success) {
      this.stats.passedTests++;
      this.stats.dailyStats[today].passed++;
    } else {
      this.stats.failedTests++;
      this.stats.dailyStats[today].failed++;
    }
  }

  // 获取统计数据
  getStats() {
    return this.stats;
  }

  // 生成图表数据
  generateChartData() {
    const dates = Object.keys(this.stats.dailyStats).sort();
    const testCounts = dates.map(date => this.stats.dailyStats[date].tests);
    const runCounts = dates.map(date => this.stats.dailyStats[date].runs);
    const passedCounts = dates.map(date => this.stats.dailyStats[date].passed);
    
    return {
      labels: dates,
      datasets: [
        {
          label: '测试次数',
          data: testCounts,
          borderColor: 'rgb(75, 192, 192)',
          backgroundColor: 'rgba(75, 192, 192, 0.2)',
          tension: 0.1,
          yAxisID: 'y'
        },
        {
          label: '运行次数',
          data: runCounts,
          borderColor: 'rgb(255, 99, 132)',
          backgroundColor: 'rgba(255, 99, 132, 0.2)',
          tension: 0.1,
          yAxisID: 'y'
        },
        {
          label: '通过测试数',
          data: passedCounts,
          borderColor: 'rgb(34, 197, 94)',
          backgroundColor: 'rgba(34, 197, 94, 0.2)',
          tension: 0.1,
          yAxisID: 'y'
        }
      ]
    };
  }

  // 生成API性能图表数据
  generateAPIPerformanceData() {
    const apiStats = this.stats.apiStats;
    const endpoints = Object.keys(apiStats);
    
    return {
      labels: endpoints,
      datasets: [
        {
          label: '总调用次数',
          data: endpoints.map(endpoint => apiStats[endpoint].calls),
          borderColor: 'rgb(59, 130, 246)',
          backgroundColor: 'rgba(59, 130, 246, 0.2)',
          tension: 0.1
        },
        {
          label: '成功次数',
          data: endpoints.map(endpoint => apiStats[endpoint].success),
          borderColor: 'rgb(34, 197, 94)',
          backgroundColor: 'rgba(34, 197, 94, 0.2)',
          tension: 0.1
        },
        {
          label: '失败次数',
          data: endpoints.map(endpoint => apiStats[endpoint].failed),
          borderColor: 'rgb(239, 68, 68)',
          backgroundColor: 'rgba(239, 68, 68, 0.2)',
          tension: 0.1
        }
      ]
    };
  }

  // 生成HTML报告
  generateHtmlReport() {
    const chartData = this.generateChartData();
    const apiPerformanceData = this.generateAPIPerformanceData();
    const apiStats = this.stats.apiStats;
    
    const html = `
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>API测试统计报告</title>
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <style>
        body {
            font-family: Arial, sans-serif;
            margin: 20px;
            background-color: #f5f5f5;
        }
        .container {
            max-width: 1400px;
            margin: 0 auto;
            background: white;
            padding: 20px;
            border-radius: 8px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }
        .header {
            text-align: center;
            margin-bottom: 30px;
            color: #333;
        }
        .stats-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }
        .stat-card {
            background: #f8f9fa;
            padding: 20px;
            border-radius: 8px;
            text-align: center;
            border-left: 4px solid #007bff;
        }
        .stat-number {
            font-size: 2em;
            font-weight: bold;
            color: #007bff;
        }
        .stat-label {
            color: #666;
            margin-top: 5px;
        }
        .chart-container {
            margin: 30px 0;
            height: 400px;
        }
        .charts-grid {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 30px;
            margin: 30px 0;
        }
        .api-stats {
            margin-top: 30px;
        }
        .api-table {
            width: 100%;
            border-collapse: collapse;
            margin-top: 15px;
        }
        .api-table th, .api-table td {
            border: 1px solid #ddd;
            padding: 12px;
            text-align: left;
        }
        .api-table th {
            background-color: #f8f9fa;
            font-weight: bold;
        }
        .success-rate {
            color: #28a745;
            font-weight: bold;
        }
        .failure-rate {
            color: #dc3545;
            font-weight: bold;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>API测试统计报告</h1>
            <p>生成时间: ${new Date().toLocaleString('zh-CN')}</p>
        </div>

        <div class="stats-grid">
            <div class="stat-card">
                <div class="stat-number">${this.stats.totalRuns}</div>
                <div class="stat-label">总运行次数</div>
            </div>
            <div class="stat-card">
                <div class="stat-number">${this.stats.totalTests}</div>
                <div class="stat-label">总测试次数</div>
            </div>
            <div class="stat-card">
                <div class="stat-number">${this.stats.passedTests}</div>
                <div class="stat-label">通过测试</div>
            </div>
            <div class="stat-card">
                <div class="stat-number">${this.stats.failedTests}</div>
                <div class="stat-label">失败测试</div>
            </div>
        </div>

        <div class="charts-grid">
            <div class="chart-container">
                <h3>测试趋势图</h3>
                <canvas id="testChart"></canvas>
            </div>
            <div class="chart-container">
                <h3>API调用统计图</h3>
                <canvas id="apiChart"></canvas>
            </div>
        </div>

        <div class="api-stats">
            <h2>API接口统计</h2>
            <table class="api-table">
                <thead>
                    <tr>
                        <th>接口</th>
                        <th>总调用次数</th>
                        <th>成功次数</th>
                        <th>失败次数</th>
                        <th>成功率</th>
                    </tr>
                </thead>
                <tbody>
                    ${Object.entries(apiStats).map(([endpoint, stats]) => {
                        const successRate = stats.calls > 0 ? ((stats.success / stats.calls) * 100).toFixed(1) : 0;
                        const failureRate = stats.calls > 0 ? ((stats.failed / stats.calls) * 100).toFixed(1) : 0;
                        return `
                            <tr>
                                <td>${endpoint}</td>
                                <td>${stats.calls}</td>
                                <td class="success-rate">${stats.success}</td>
                                <td class="failure-rate">${stats.failed}</td>
                                <td>
                                    <span class="success-rate">${successRate}%</span> / 
                                    <span class="failure-rate">${failureRate}%</span>
                                </td>
                            </tr>
                        `;
                    }).join('')}
                </tbody>
            </table>
        </div>
    </div>

    <script>
        // 测试趋势图
        const testCtx = document.getElementById('testChart').getContext('2d');
        new Chart(testCtx, {
            type: 'line',
            data: ${JSON.stringify(chartData)},
            options: {
                responsive: true,
                maintainAspectRatio: false,
                plugins: {
                    title: {
                        display: true,
                        text: 'API测试趋势图'
                    },
                    legend: {
                        display: true,
                        position: 'top'
                    }
                },
                scales: {
                    y: {
                        beginAtZero: true,
                        title: {
                            display: true,
                            text: '次数'
                        }
                    },
                    x: {
                        title: {
                            display: true,
                            text: '日期'
                        }
                    }
                }
            }
        });
        
        // API调用统计图
        const apiCtx = document.getElementById('apiChart').getContext('2d');
        new Chart(apiCtx, {
            type: 'bar',
            data: ${JSON.stringify(apiPerformanceData)},
            options: {
                responsive: true,
                maintainAspectRatio: false,
                plugins: {
                    title: {
                        display: true,
                        text: 'API调用统计'
                    },
                    legend: {
                        display: true,
                        position: 'top'
                    }
                },
                scales: {
                    y: {
                        beginAtZero: true,
                        title: {
                            display: true,
                            text: '调用次数'
                        }
                    }
                }
            }
        });
    </script>
</body>
</html>`;

    const reportPath = path.join(__dirname, 'test-stats-report.html');
    fs.writeFileSync(reportPath, html);
    console.log(`测试统计报告已生成: ${reportPath}`);
    return reportPath;
  }
}

module.exports = TestStats;   
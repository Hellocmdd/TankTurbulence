#!/usr/bin/env node

const fs = require('fs');
const path = require('path');

class MetricsReport {
    constructor() {
        this.report = {
            timestamp: new Date().toISOString(),
            coverage: {},
            testCases: {},
            performance: {},
            summary: {}
        };
    }

    // 统计测试用例数量
    countTestCases() {
        // 尝试从测试用例报告文件读取
        const testCasesFile = 'test-cases-report.json';
        if (fs.existsSync(testCasesFile)) {
            try {
                const testCasesData = JSON.parse(fs.readFileSync(testCasesFile, 'utf8'));
                this.report.testCases = testCasesData.details;
                console.log('✅ 从测试用例报告文件读取数据');
                return;
            } catch (error) {
                console.log('测试用例报告文件读取失败，使用直接统计...');
            }
        }

        // 直接统计测试用例
        const testFiles = [
            'test/unit-tests.js',
            'test/integration-tests.js', 
            'test/functional-tests.js',
            'test/performance-simple-tests.js',
            'test/concurrency-simple-tests.js',
            'test/api.test.js'
        ];

        this.report.testCases = {};
        let totalCases = 0;

        testFiles.forEach(file => {
            if (fs.existsSync(file)) {
                const content = fs.readFileSync(file, 'utf8');
                const count = (content.match(/it\(/g) || []).length;
                const fileName = path.basename(file, '.js');
                this.report.testCases[fileName] = count;
                totalCases += count;
            }
        });

        this.report.testCases.total = totalCases;
        this.report.testCases.apiTestCases = this.report.testCases['api.test'] && this.report.testCases['api.test'].testCases ? this.report.testCases['api.test'].testCases : 0;
    }

    // 读取覆盖率数据
    readCoverageData() {
        const coverageFile = 'coverage/coverage-summary.json';
        if (fs.existsSync(coverageFile)) {
            try {
                const coverageData = JSON.parse(fs.readFileSync(coverageFile, 'utf8'));
                this.report.coverage = {
                    statements: coverageData.total.statements.pct,
                    branches: coverageData.total.branches.pct,
                    functions: coverageData.total.functions.pct,
                    lines: coverageData.total.lines.pct
                };
            } catch (error) {
                console.log('覆盖率文件读取失败，尝试读取其他格式...');
                this.readCoverageFromText();
            }
        } else {
            this.readCoverageFromText();
        }
    }

    // 从文本文件读取覆盖率
    readCoverageFromText() {
        const textFile = 'coverage/coverage.txt';
        if (fs.existsSync(textFile)) {
            const content = fs.readFileSync(textFile, 'utf8');
            const lines = content.split('\n');
            
            lines.forEach(line => {
                if (line.includes('Statements')) {
                    const match = line.match(/(\d+\.?\d*)%/);
                    if (match) this.report.coverage.statements = parseFloat(match[1]);
                }
                if (line.includes('Branches')) {
                    const match = line.match(/(\d+\.?\d*)%/);
                    if (match) this.report.coverage.branches = parseFloat(match[1]);
                }
                if (line.includes('Functions')) {
                    const match = line.match(/(\d+\.?\d*)%/);
                    if (match) this.report.coverage.functions = parseFloat(match[1]);
                }
                if (line.includes('Lines')) {
                    const match = line.match(/(\d+\.?\d*)%/);
                    if (match) this.report.coverage.lines = parseFloat(match[1]);
                }
            });
        }
    }

    // 读取性能测试数据
    readPerformanceData() {
        const perfFile = 'performance-metrics.json';
        if (fs.existsSync(perfFile)) {
            try {
                const perfData = JSON.parse(fs.readFileSync(perfFile, 'utf8'));
                this.report.performance = {
                    apiMetrics: perfData.api || {},
                    systemMetrics: perfData.system || {},
                    loadTest: perfData.loadTest?.summary || {}
                };
            } catch (error) {
                console.log('性能数据文件读取失败');
            }
        }
    }

    // 生成HTML报告
    generateHTMLReport() {
        const html = `
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>坦克大战API - 综合指标报告</title>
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
        .content {
            padding: 30px;
        }
        .metrics-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }
        .metric-card {
            background: #f8f9fa;
            border-radius: 10px;
            padding: 20px;
            box-shadow: 0 5px 15px rgba(0,0,0,0.08);
        }
        .metric-card h3 {
            margin-top: 0;
            color: #333;
            border-bottom: 2px solid #667eea;
            padding-bottom: 10px;
        }
        .metric-item {
            display: flex;
            justify-content: space-between;
            margin: 10px 0;
            padding: 5px 0;
        }
        .metric-label {
            font-weight: bold;
            color: #666;
        }
        .metric-value {
            color: #333;
        }
        .coverage-bar {
            background: #e9ecef;
            height: 20px;
            border-radius: 10px;
            overflow: hidden;
            margin: 10px 0;
        }
        .coverage-fill {
            background: linear-gradient(90deg, #28a745, #20c997);
            height: 100%;
            transition: width 0.3s ease;
        }
        .performance-chart {
            background: white;
            border-radius: 10px;
            padding: 20px;
            margin-top: 20px;
            box-shadow: 0 5px 15px rgba(0,0,0,0.08);
        }
        .chart-bar {
            background: linear-gradient(90deg, #667eea, #764ba2);
            height: 30px;
            border-radius: 15px;
            margin: 10px 0;
            position: relative;
            overflow: hidden;
        }
        .chart-label {
            display: flex;
            justify-content: space-between;
            margin-bottom: 5px;
        }
        .success-rate {
            font-size: 2em;
            font-weight: bold;
            text-align: center;
            color: #28a745;
            margin: 20px 0;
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
            <h1>🚀 坦克大战API - 综合指标报告</h1>
            <p>单元测试覆盖率 | 接口测试用例数 | 性能测试指标</p>
        </div>
        
        <div class="content">
            <div class="success-rate">
                综合指标报告
            </div>
            
            <div class="metrics-grid">
                <div class="metric-card">
                    <h3>📊 单元测试覆盖率</h3>
                    <div class="metric-item">
                        <span class="metric-label">语句覆盖率:</span>
                        <span class="metric-value">${this.report.coverage.statements || 0}%</span>
                    </div>
                    <div class="coverage-bar">
                        <div class="coverage-fill" style="width: ${this.report.coverage.statements || 0}%"></div>
                    </div>
                    
                    <div class="metric-item">
                        <span class="metric-label">分支覆盖率:</span>
                        <span class="metric-value">${this.report.coverage.branches || 0}%</span>
                    </div>
                    <div class="coverage-bar">
                        <div class="coverage-fill" style="width: ${this.report.coverage.branches || 0}%"></div>
                    </div>
                    
                    <div class="metric-item">
                        <span class="metric-label">函数覆盖率:</span>
                        <span class="metric-value">${this.report.coverage.functions || 0}%</span>
                    </div>
                    <div class="coverage-bar">
                        <div class="coverage-fill" style="width: ${this.report.coverage.functions || 0}%"></div>
                    </div>
                    
                    <div class="metric-item">
                        <span class="metric-label">行覆盖率:</span>
                        <span class="metric-value">${this.report.coverage.lines || 0}%</span>
                    </div>
                    <div class="coverage-bar">
                        <div class="coverage-fill" style="width: ${this.report.coverage.lines || 0}%"></div>
                    </div>
                </div>
                
                <div class="metric-card">
                    <h3>🧪 接口测试用例数</h3>
                    <div class="metric-item">
                        <span class="metric-label">API测试用例:</span>
                        <span class="metric-value">${this.report.testCases.apiTestCases || 0}</span>
                    </div>
                    <div class="metric-item">
                        <span class="metric-label">单元测试用例:</span>
                        <span class="metric-value">${this.report.testCases.unit || 0}</span>
                    </div>
                    <div class="metric-item">
                        <span class="metric-label">集成测试用例:</span>
                        <span class="metric-value">${this.report.testCases.integration || 0}</span>
                    </div>
                    <div class="metric-item">
                        <span class="metric-label">功能测试用例:</span>
                        <span class="metric-value">${this.report.testCases.functional || 0}</span>
                    </div>
                    <div class="metric-item">
                        <span class="metric-label">性能测试用例:</span>
                        <span class="metric-value">${this.report.testCases.performance || 0}</span>
                    </div>
                    <div class="metric-item">
                        <span class="metric-label">并发测试用例:</span>
                        <span class="metric-value">${this.report.testCases.concurrency || 0}</span>
                    </div>
                    <div class="metric-item">
                        <span class="metric-label">总测试用例:</span>
                        <span class="metric-value"><strong>${this.report.testCases.total || 0}</strong></span>
                    </div>
                </div>
                
                <div class="metric-card">
                    <h3>⚡ 接口性能测试</h3>
                    ${this.generatePerformanceMetrics()}
                </div>
            </div>
            
            <div class="performance-chart">
                <h3>📈 性能指标详情</h3>
                ${this.generatePerformanceDetails()}
            </div>
        </div>
        
        <div class="timestamp">
            报告生成时间: ${new Date(this.report.timestamp).toLocaleString()}
        </div>
    </div>
</body>
</html>`;

        const reportPath = 'metrics-report.html';
        fs.writeFileSync(reportPath, html);
        console.log(`✅ 综合指标报告已生成: ${reportPath}`);
        return reportPath;
    }

    generatePerformanceMetrics() {
        const perf = this.report.performance;
        if (!perf.apiMetrics || Object.keys(perf.apiMetrics).length === 0) {
            return '<p>性能数据未收集</p>';
        }

        let html = '';
        Object.entries(perf.apiMetrics).forEach(([endpoint, data]) => {
            if (data.responseTime) {
                const time = data.responseTime.replace('ms', '');
                html += `
                <div class="metric-item">
                    <span class="metric-label">${endpoint}:</span>
                    <span class="metric-value">${data.responseTime}</span>
                </div>`;
            }
        });

        if (perf.loadTest && perf.loadTest.successRate) {
            html += `
            <div class="metric-item">
                <span class="metric-label">负载测试成功率:</span>
                <span class="metric-value">${perf.loadTest.successRate}</span>
            </div>
            <div class="metric-item">
                <span class="metric-label">平均响应时间:</span>
                <span class="metric-value">${perf.loadTest.averageResponseTime || 'N/A'}</span>
            </div>`;
        }

        return html;
    }

    generatePerformanceDetails() {
        const perf = this.report.performance;
        if (!perf.systemMetrics || Object.keys(perf.systemMetrics).length === 0) {
            return '<p>系统性能数据未收集</p>';
        }

        return `
        <div class="metrics-grid">
            <div class="metric-card">
                <h4>系统资源</h4>
                <div class="metric-item">
                    <span class="metric-label">内存使用率:</span>
                    <span class="metric-value">${perf.systemMetrics.memoryUsage || 'N/A'}</span>
                </div>
                <div class="metric-item">
                    <span class="metric-label">CPU核心数:</span>
                    <span class="metric-value">${perf.systemMetrics.cpuCount || 'N/A'}</span>
                </div>
            </div>
        </div>`;
    }

    generateReport() {
        console.log('📊 生成综合指标报告...');
        
        this.countTestCases();
        this.readCoverageData();
        this.readPerformanceData();
        
        // 生成摘要
        const coverageValues = [
            this.report.coverage.statements && typeof this.report.coverage.statements === 'object' ? this.report.coverage.statements.pct : 0,
            this.report.coverage.branches && typeof this.report.coverage.branches === 'object' ? this.report.coverage.branches.pct : 0,
            this.report.coverage.functions && typeof this.report.coverage.functions === 'object' ? this.report.coverage.functions.pct : 0,
            this.report.coverage.lines && typeof this.report.coverage.lines === 'object' ? this.report.coverage.lines.pct : 0
        ];
        
        this.report.summary = {
            totalTestCases: this.report.testCases.total || 0,
            apiTestCases: this.report.testCases.apiTestCases || 0,
            averageCoverage: coverageValues.reduce((a, b) => a + b, 0) / coverageValues.length
        };
        
        const htmlPath = this.generateHTMLReport();
        
        // 保存JSON数据
        const jsonPath = 'metrics-report.json';
        fs.writeFileSync(jsonPath, JSON.stringify(this.report, null, 2));
        console.log(`✅ JSON数据已保存: ${jsonPath}`);
        
        // 打印摘要
        console.log('\n📋 指标摘要:');
        console.log(`总测试用例数: ${this.report.summary.totalTestCases}`);
        console.log(`API测试用例数: ${this.report.summary.apiTestCases}`);
        console.log(`平均覆盖率: ${this.report.summary.averageCoverage.toFixed(1)}%`);
        
        return { htmlPath, jsonPath };
    }
}

// 如果直接运行此脚本
if (require.main === module) {
    const report = new MetricsReport();
    report.generateReport();
}

module.exports = MetricsReport; 
#!/usr/bin/env node

const axios = require('axios');
const fs = require('fs');
const path = require('path');
const os = require('os');

class PerformanceMetrics {
    constructor() {
        this.baseUrl = 'http://localhost:3000';
        this.metrics = {
            api: {},
            system: {},
            timestamp: new Date().toISOString(),
            loadTest: {}
        };
    }

    async collectSystemMetrics() {
        console.log('📊 收集系统性能指标...');
        
        const totalMem = os.totalmem();
        const freeMem = os.freemem();
        const usedMem = totalMem - freeMem;
        
        this.metrics.system = {
            platform: os.platform(),
            arch: os.arch(),
            nodeVersion: process.version,
            totalMemory: totalMem,
            freeMemory: freeMem,
            usedMemory: usedMem,
            memoryUsage: (usedMem / totalMem * 100).toFixed(2) + '%',
            cpuCount: os.cpus().length,
            loadAverage: os.loadavg(),
            uptime: os.uptime(),
            hostname: os.hostname()
        };
    }

    async collectAPIMetrics() {
        console.log('🌐 收集API性能指标...');
        
        const endpoints = [
            { path: '/health', method: 'GET', name: 'Health Check' },
            { path: '/api/leaderboard', method: 'GET', name: 'Leaderboard' },
            { path: '/api/leaderboard?limit=10', method: 'GET', name: 'Leaderboard Limited' },
            { path: '/api/leaderboard?limit=500', method: 'GET', name: 'Leaderboard Large' }
        ];

        for (const endpoint of endpoints) {
            try {
                const startTime = Date.now();
                const response = await axios({
                    method: endpoint.method,
                    url: `${this.baseUrl}${endpoint.path}`,
                    timeout: 10000
                });
                const endTime = Date.now();
                const responseTime = endTime - startTime;

                this.metrics.api[endpoint.name] = {
                    status: response.status,
                    responseTime: responseTime + 'ms',
                    dataSize: JSON.stringify(response.data).length,
                    timestamp: new Date().toISOString()
                };

                console.log(`✅ ${endpoint.name}: ${responseTime}ms`);
            } catch (error) {
                this.metrics.api[endpoint.name] = {
                    error: error.message,
                    status: error.response?.status || 'N/A',
                    timestamp: new Date().toISOString()
                };
                console.log(`❌ ${endpoint.name}: ${error.message}`);
            }
        }
    }

    async runLoadTest() {
        console.log('⚡ 运行负载测试...');
        
        const concurrentRequests = 10;
        const totalRequests = 50;
        const results = [];

        for (let i = 0; i < totalRequests; i += concurrentRequests) {
            const batch = [];
            for (let j = 0; j < concurrentRequests && i + j < totalRequests; j++) {
                batch.push(this.makeRequest());
            }
            
            const batchStart = Date.now();
            const batchResults = await Promise.allSettled(batch);
            const batchEnd = Date.now();
            
            results.push({
                batch: Math.floor(i / concurrentRequests) + 1,
                startTime: batchStart,
                endTime: batchEnd,
                duration: batchEnd - batchStart,
                results: batchResults
            });
        }

        this.metrics.loadTest = {
            concurrentRequests,
            totalRequests,
            results,
            summary: this.calculateLoadTestSummary(results)
        };
    }

    async makeRequest() {
        const startTime = Date.now();
        try {
            const response = await axios.get(`${this.baseUrl}/api/leaderboard?limit=10`, {
                timeout: 5000
            });
            const endTime = Date.now();
            return {
                success: true,
                responseTime: endTime - startTime,
                status: response.status
            };
        } catch (error) {
            const endTime = Date.now();
            return {
                success: false,
                responseTime: endTime - startTime,
                error: error.message
            };
        }
    }

    calculateLoadTestSummary(results) {
        const allResponseTimes = results.flatMap(batch => 
            batch.results
                .filter(result => result.status === 'fulfilled' && result.value.success)
                .map(result => result.value.responseTime)
        );

        if (allResponseTimes.length === 0) {
            return { error: 'No successful requests' };
        }

        const sorted = allResponseTimes.sort((a, b) => a - b);
        const avg = allResponseTimes.reduce((a, b) => a + b, 0) / allResponseTimes.length;
        const median = sorted[Math.floor(sorted.length / 2)];
        const p95 = sorted[Math.floor(sorted.length * 0.95)];
        const p99 = sorted[Math.floor(sorted.length * 0.99)];

        return {
            totalRequests: results.length * 10,
            successfulRequests: allResponseTimes.length,
            successRate: (allResponseTimes.length / (results.length * 10) * 100).toFixed(2) + '%',
            averageResponseTime: avg.toFixed(2) + 'ms',
            medianResponseTime: median + 'ms',
            p95ResponseTime: p95 + 'ms',
            p99ResponseTime: p99 + 'ms',
            minResponseTime: Math.min(...allResponseTimes) + 'ms',
            maxResponseTime: Math.max(...allResponseTimes) + 'ms'
        };
    }

    generateHTMLReport() {
        console.log('📄 生成HTML报告...');
        
        const html = `
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>坦克大战API性能指标报告</title>
    <style>
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            margin: 0;
            padding: 20px;
            background-color: #f5f5f5;
        }
        .container {
            max-width: 1200px;
            margin: 0 auto;
            background: white;
            border-radius: 8px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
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
        .header p {
            margin: 10px 0 0 0;
            opacity: 0.9;
        }
        .content {
            padding: 30px;
        }
        .section {
            margin-bottom: 40px;
        }
        .section h2 {
            color: #333;
            border-bottom: 2px solid #667eea;
            padding-bottom: 10px;
            margin-bottom: 20px;
        }
        .metric-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
            gap: 20px;
            margin-bottom: 20px;
        }
        .metric-card {
            background: #f8f9fa;
            border: 1px solid #e9ecef;
            border-radius: 6px;
            padding: 20px;
            text-align: center;
        }
        .metric-card h3 {
            margin: 0 0 10px 0;
            color: #495057;
            font-size: 1.1em;
        }
        .metric-value {
            font-size: 2em;
            font-weight: bold;
            color: #667eea;
            margin: 10px 0;
        }
        .metric-label {
            color: #6c757d;
            font-size: 0.9em;
        }
        .api-table {
            width: 100%;
            border-collapse: collapse;
            margin-top: 20px;
        }
        .api-table th,
        .api-table td {
            padding: 12px;
            text-align: left;
            border-bottom: 1px solid #dee2e6;
        }
        .api-table th {
            background-color: #f8f9fa;
            font-weight: 600;
            color: #495057;
        }
        .api-table tr:hover {
            background-color: #f8f9fa;
        }
        .status-success {
            color: #28a745;
            font-weight: bold;
        }
        .status-error {
            color: #dc3545;
            font-weight: bold;
        }
        .load-test-summary {
            background: #e3f2fd;
            border: 1px solid #bbdefb;
            border-radius: 6px;
            padding: 20px;
            margin-top: 20px;
        }
        .timestamp {
            text-align: center;
            color: #6c757d;
            font-size: 0.9em;
            margin-top: 30px;
            padding-top: 20px;
            border-top: 1px solid #dee2e6;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>🚀 坦克大战API性能指标报告</h1>
            <p>全面的API性能和系统资源监控报告</p>
        </div>
        
        <div class="content">
            <div class="section">
                <h2>🖥️ 系统性能指标</h2>
                <div class="metric-grid">
                    <div class="metric-card">
                        <h3>内存使用率</h3>
                        <div class="metric-value">${this.metrics.system.memoryUsage}</div>
                        <div class="metric-label">已使用 / 总内存</div>
                    </div>
                    <div class="metric-card">
                        <h3>CPU核心数</h3>
                        <div class="metric-value">${this.metrics.system.cpuCount}</div>
                        <div class="metric-label">可用处理器核心</div>
                    </div>
                    <div class="metric-card">
                        <h3>系统运行时间</h3>
                        <div class="metric-value">${Math.floor(this.metrics.system.uptime / 3600)}h</div>
                        <div class="metric-label">系统启动时长</div>
                    </div>
                    <div class="metric-card">
                        <h3>Node.js版本</h3>
                        <div class="metric-value">${this.metrics.system.nodeVersion}</div>
                        <div class="metric-label">运行时版本</div>
                    </div>
                </div>
            </div>

            <div class="section">
                <h2>🌐 API性能指标</h2>
                <table class="api-table">
                    <thead>
                        <tr>
                            <th>端点</th>
                            <th>状态</th>
                            <th>响应时间</th>
                            <th>数据大小</th>
                            <th>时间戳</th>
                        </tr>
                    </thead>
                    <tbody>
                        ${Object.entries(this.metrics.api).map(([name, data]) => `
                            <tr>
                                <td><strong>${name}</strong></td>
                                <td class="${data.error ? 'status-error' : 'status-success'}">
                                    ${data.error ? '错误' : data.status}
                                </td>
                                <td>${data.responseTime || 'N/A'}</td>
                                <td>${data.dataSize ? data.dataSize + ' bytes' : 'N/A'}</td>
                                <td>${new Date(data.timestamp).toLocaleString()}</td>
                            </tr>
                        `).join('')}
                    </tbody>
                </table>
            </div>

            ${this.metrics.loadTest ? `
            <div class="section">
                <h2>⚡ 负载测试结果</h2>
                <div class="load-test-summary">
                    <h3>测试摘要</h3>
                    <div class="metric-grid">
                        <div class="metric-card">
                            <h3>总请求数</h3>
                            <div class="metric-value">${this.metrics.loadTest.summary.totalRequests}</div>
                        </div>
                        <div class="metric-card">
                            <h3>成功率</h3>
                            <div class="metric-value">${this.metrics.loadTest.summary.successRate}</div>
                        </div>
                        <div class="metric-card">
                            <h3>平均响应时间</h3>
                            <div class="metric-value">${this.metrics.loadTest.summary.averageResponseTime}</div>
                        </div>
                        <div class="metric-card">
                            <h3>P95响应时间</h3>
                            <div class="metric-value">${this.metrics.loadTest.summary.p95ResponseTime}</div>
                        </div>
                    </div>
                </div>
            </div>
            ` : ''}
        </div>
        
        <div class="timestamp">
            报告生成时间: ${new Date(this.metrics.timestamp).toLocaleString()}
        </div>
    </div>
</body>
</html>`;

        const reportPath = path.join(__dirname, 'performance-metrics-report.html');
        fs.writeFileSync(reportPath, html);
        console.log(`✅ HTML报告已生成: ${reportPath}`);
        
        return reportPath;
    }

    generateJSONReport() {
        console.log('📄 生成JSON报告...');
        
        const jsonPath = path.join(__dirname, 'performance-metrics.json');
        fs.writeFileSync(jsonPath, JSON.stringify(this.metrics, null, 2));
        console.log(`✅ JSON报告已生成: ${jsonPath}`);
        
        return jsonPath;
    }

    async run() {
        try {
            console.log('🚀 开始收集性能指标...\n');
            
            await this.collectSystemMetrics();
            await this.collectAPIMetrics();
            await this.runLoadTest();
            
            const htmlPath = this.generateHTMLReport();
            const jsonPath = this.generateJSONReport();
            
            console.log('\n📊 性能指标收集完成!');
            console.log(`📄 HTML报告: ${htmlPath}`);
            console.log(`📄 JSON报告: ${jsonPath}`);
            
            // 打印关键指标
            console.log('\n📈 关键指标摘要:');
            console.log(`内存使用率: ${this.metrics.system.memoryUsage}`);
            console.log(`CPU核心数: ${this.metrics.system.cpuCount}`);
            
            if (this.metrics.loadTest?.summary) {
                const summary = this.metrics.loadTest.summary;
                console.log(`负载测试成功率: ${summary.successRate}`);
                console.log(`平均响应时间: ${summary.averageResponseTime}`);
                console.log(`P95响应时间: ${summary.p95ResponseTime}`);
            }
            
        } catch (error) {
            console.error('❌ 性能指标收集失败:', error.message);
            process.exit(1);
        }
    }
}

// 如果直接运行此脚本
if (require.main === module) {
    const metrics = new PerformanceMetrics();
    metrics.run();
}

module.exports = PerformanceMetrics; 
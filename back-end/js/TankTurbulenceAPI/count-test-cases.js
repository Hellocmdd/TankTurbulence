#!/usr/bin/env node

const fs = require('fs');
const path = require('path');

class TestCaseCounter {
    constructor() {
        this.testFiles = [
            'test/unit-tests.js',
            'test/integration-tests.js',
            'test/functional-tests.js',
            'test/performance-simple-tests.js',
            'test/concurrency-simple-tests.js',
            'test/api.test.js'
        ];
        this.results = {};
    }

    // 统计单个文件的测试用例
    countTestCasesInFile(filePath) {
        if (!fs.existsSync(filePath)) {
            console.log(`⚠️  文件不存在: ${filePath}`);
            return 0;
        }

        try {
            const content = fs.readFileSync(filePath, 'utf8');
            const testCases = (content.match(/it\(/g) || []).length;
            const describeBlocks = (content.match(/describe\(/g) || []).length;
            
            console.log(`✅ ${filePath}: ${testCases} 个测试用例, ${describeBlocks} 个测试组`);
            return testCases;
        } catch (error) {
            console.error(`❌ 读取文件失败 ${filePath}:`, error.message);
            return 0;
        }
    }

    // 统计所有测试用例
    countAllTestCases() {
        console.log('📊 开始统计测试用例...\n');
        
        let totalCases = 0;
        let totalDescribeBlocks = 0;

        this.testFiles.forEach(file => {
            if (fs.existsSync(file)) {
                const content = fs.readFileSync(file, 'utf8');
                const count = (content.match(/it\(/g) || []).length;
                const fileName = path.basename(file, '.js');
                // 分类统计
                if (fileName === 'unit-tests') this.results.unit = count;
                else if (fileName === 'integration-tests') this.results.integration = count;
                else if (fileName === 'functional-tests') this.results.functional = count;
                else if (fileName === 'performance-simple-tests') this.results.performance = count;
                else if (fileName === 'concurrency-simple-tests') this.results.concurrency = count;
                else if (fileName === 'api.test') this.results.api = count;
                totalCases += count;
            }
        });
        this.results.total = totalCases;
        this.results.apiTestCases = this.results.api || 0;

        console.log('\n📋 测试用例统计结果:');
        console.log('='.repeat(50));
        
        Object.entries(this.results).forEach(([name, data]) => {
            if (name !== 'total' && name !== 'apiTestCases') {
                console.log(`${name.padEnd(20)}: ${data} 个测试用例`);
            }
        });
        
        console.log('='.repeat(50));
        console.log(`总测试用例数: ${totalCases}`);
        console.log(`API测试用例数: ${this.results.apiTestCases}`);
        
        return this.results;
    }

    // 生成详细报告
    generateDetailedReport() {
        const report = {
            timestamp: new Date().toISOString(),
            summary: {
                totalTestCases: this.results.total || 0,
                apiTestCases: this.results.apiTestCases || 0,
                testFiles: Object.keys(this.results).filter(k => k !== 'total' && k !== 'apiTestCases').length
            },
            details: this.results
        };

        // 保存JSON报告
        const jsonPath = 'test-cases-report.json';
        fs.writeFileSync(jsonPath, JSON.stringify(report, null, 2));
        console.log(`✅ 测试用例报告已保存: ${jsonPath}`);

        // 生成HTML报告
        this.generateHTMLReport(report);
        
        return report;
    }

    // 生成HTML报告
    generateHTMLReport(report) {
        const html = `
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>测试用例统计报告</title>
    <style>
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            margin: 0;
            padding: 20px;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
        }
        .container {
            max-width: 1000px;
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
        .summary-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }
        .summary-card {
            background: #f8f9fa;
            border-radius: 10px;
            padding: 20px;
            text-align: center;
            box-shadow: 0 5px 15px rgba(0,0,0,0.08);
        }
        .summary-number {
            font-size: 2.5em;
            font-weight: bold;
            color: #667eea;
            margin-bottom: 10px;
        }
        .summary-label {
            color: #666;
            font-weight: bold;
        }
        .details-table {
            width: 100%;
            border-collapse: collapse;
            margin-top: 20px;
            background: white;
            border-radius: 10px;
            overflow: hidden;
            box-shadow: 0 5px 15px rgba(0,0,0,0.08);
        }
        .details-table th,
        .details-table td {
            padding: 15px;
            text-align: left;
            border-bottom: 1px solid #dee2e6;
        }
        .details-table th {
            background: #667eea;
            color: white;
            font-weight: bold;
        }
        .details-table tr:hover {
            background: #f8f9fa;
        }
        .test-count {
            font-weight: bold;
            color: #28a745;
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
            <h1>🧪 测试用例统计报告</h1>
            <p>详细的测试用例分布和统计信息</p>
        </div>
        
        <div class="content">
            <div class="summary-grid">
                <div class="summary-card">
                    <div class="summary-number">${report.summary.totalTestCases}</div>
                    <div class="summary-label">总测试用例</div>
                </div>
                <div class="summary-card">
                    <div class="summary-number">${report.summary.apiTestCases}</div>
                    <div class="summary-label">API测试用例</div>
                </div>
                <div class="summary-card">
                    <div class="summary-number">${report.summary.testFiles}</div>
                    <div class="summary-label">测试文件数</div>
                </div>
            </div>
            
            <h3>📊 详细统计</h3>
            <table class="details-table">
                <thead>
                    <tr>
                        <th>测试文件</th>
                        <th>测试用例数</th>
                        <th>文件路径</th>
                    </tr>
                </thead>
                <tbody>
                    ${Object.entries(report.details)
                        .filter(([name]) => name !== 'total' && name !== 'apiTestCases')
                        .map(([name, data]) => `
                        <tr>
                            <td><strong>${name}</strong></td>
                            <td class="test-count">${data}</td>
                            <td>${name === 'unit' ? 'unit-tests.js' : name === 'integration' ? 'integration-tests.js' : name === 'functional' ? 'functional-tests.js' : name === 'performance' ? 'performance-simple-tests.js' : name === 'concurrency' ? 'concurrency-simple-tests.js' : 'api.test.js'}</td>
                        </tr>
                        `).join('')}
                </tbody>
            </table>
        </div>
        
        <div class="timestamp">
            报告生成时间: ${new Date(report.timestamp).toLocaleString()}
        </div>
    </div>
</body>
</html>`;

        const htmlPath = 'test-cases-report.html';
        fs.writeFileSync(htmlPath, html);
        console.log(`✅ HTML报告已生成: ${htmlPath}`);
    }

    // 运行完整的统计
    run() {
        console.log('🚀 开始测试用例统计...\n');
        
        try {
            this.countAllTestCases();
            const report = this.generateDetailedReport();
            
            console.log('\n🎉 测试用例统计完成!');
            console.log(`总测试用例数: ${report.summary.totalTestCases}`);
            console.log(`API测试用例数: ${report.summary.apiTestCases}`);
            
            return report;
        } catch (error) {
            console.error('❌ 测试用例统计失败:', error.message);
            throw error;
        }
    }
}

// 如果直接运行此脚本
if (require.main === module) {
    const counter = new TestCaseCounter();
    try {
        counter.run();
    } catch (error) {
        console.error('❌ 测试用例统计失败:', error);
        process.exit(1);
    }
}

module.exports = TestCaseCounter; 
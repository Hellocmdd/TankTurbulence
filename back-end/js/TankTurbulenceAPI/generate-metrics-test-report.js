#!/usr/bin/env node

const fs = require('fs');
const path = require('path');

// 读取JSON文件辅助函数
function readJson(file) {
    if (fs.existsSync(file)) {
        try {
            return JSON.parse(fs.readFileSync(file, 'utf8'));
        } catch (e) {
            console.log(`读取 ${file} 失败:`, e.message);
        }
    }
    return null;
}

// 读取HTML片段辅助函数
function readHtml(file) {
    if (fs.existsSync(file)) {
        try {
            return fs.readFileSync(file, 'utf8');
        } catch (e) {
            console.log(`读取 ${file} 失败:`, e.message);
        }
    }
    return '';
}

// 主要数据文件路径
const CASES_PATH = 'test-cases-report.json';
const COVERAGE_PATH = 'coverage/coverage-summary.json';
const PERF_PATH = 'performance-metrics.json';
const TEST_STATS_HTML = 'test/test-stats-report.html';

// 读取数据
const cases = readJson(CASES_PATH)?.details || {};
const coverage = readJson(COVERAGE_PATH)?.total || {};
const perf = readJson(PERF_PATH) || {};
const testStatsHtml = readHtml(TEST_STATS_HTML);

// 处理覆盖率
const cov = {
    statements: coverage.statements?.pct ?? 0,
    branches: coverage.branches?.pct ?? 0,
    functions: coverage.functions?.pct ?? 0,
    lines: coverage.lines?.pct ?? 0
};

// 处理用例统计
const caseTotal = cases.total || 0;
const apiCases = cases.apiTestCases || 0;
const unitCases = cases.unit || 0;
const integrationCases = cases.integration || 0;
const functionalCases = cases.functional || 0;
const performanceCases = cases.performance || 0;
const concurrencyCases = cases.concurrency || 0;

// 处理性能
const apiMetrics = perf.api || {};
const systemMetrics = perf.system || {};
const loadTest = perf.loadTest?.summary || {};

// 报告生成时间
const now = new Date().toLocaleString();

// 生成HTML
const html = `
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>坦克大战API - 综合测试与质量报告</title>
    <style>
        body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; margin: 0; padding: 20px; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); min-height: 100vh; }
        .container { max-width: 1200px; margin: 0 auto; background: white; border-radius: 15px; box-shadow: 0 20px 40px rgba(0,0,0,0.1); overflow: hidden; }
        .header { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); color: white; padding: 30px; text-align: center; }
        .header h1 { margin: 0; font-size: 2.5em; font-weight: 300; }
        .header .subtitle { margin-top: 10px; opacity: 0.9; font-size: 1.1em; }
        .section { padding: 30px; }
        .metrics-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px; margin-bottom: 30px; }
        .metric-card { background: #f8f9fa; border-radius: 10px; padding: 20px; box-shadow: 0 5px 15px rgba(0,0,0,0.08); }
        .metric-card h3 { margin-top: 0; color: #333; border-bottom: 2px solid #667eea; padding-bottom: 10px; }
        .metric-item { display: flex; justify-content: space-between; margin: 10px 0; padding: 5px 0; }
        .metric-label { font-weight: bold; color: #666; }
        .metric-value { color: #333; }
        .coverage-bar { background: #e9ecef; height: 20px; border-radius: 10px; overflow: hidden; margin: 10px 0; }
        .coverage-fill { background: linear-gradient(90deg, #28a745, #20c997); height: 100%; transition: width 0.3s ease; }
        .success-rate { font-size: 2em; font-weight: bold; text-align: center; color: #28a745; margin: 20px 0; }
        .timestamp { text-align: center; color: #666; margin-top: 30px; padding-top: 20px; border-top: 1px solid #dee2e6; }
        .section-title { font-size: 1.5em; color: #333; margin-bottom: 20px; }
        .test-stats-html { margin-top: 40px; border-top: 1px solid #eee; padding-top: 30px; }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>🚀 坦克大战API - 综合测试与质量报告</h1>
            <div class="subtitle">测试统计 | 覆盖率 | 性能 | 用例 | 生成时间：${now}</div>
        </div>
        <div class="section">
            <div class="metrics-grid">
                <div class="metric-card">
                    <h3>📊 单元测试覆盖率</h3>
                    <div class="metric-item"><span class="metric-label">语句覆盖率:</span><span class="metric-value">${cov.statements}%</span></div>
                    <div class="coverage-bar"><div class="coverage-fill" style="width: ${cov.statements}%"></div></div>
                    <div class="metric-item"><span class="metric-label">分支覆盖率:</span><span class="metric-value">${cov.branches}%</span></div>
                    <div class="coverage-bar"><div class="coverage-fill" style="width: ${cov.branches}%"></div></div>
                    <div class="metric-item"><span class="metric-label">函数覆盖率:</span><span class="metric-value">${cov.functions}%</span></div>
                    <div class="coverage-bar"><div class="coverage-fill" style="width: ${cov.functions}%"></div></div>
                    <div class="metric-item"><span class="metric-label">行覆盖率:</span><span class="metric-value">${cov.lines}%</span></div>
                    <div class="coverage-bar"><div class="coverage-fill" style="width: ${cov.lines}%"></div></div>
                </div>
                <div class="metric-card">
                    <h3>🧪 测试用例统计</h3>
                    <div class="metric-item"><span class="metric-label">API测试用例:</span><span class="metric-value">${apiCases}</span></div>
                    <div class="metric-item"><span class="metric-label">单元测试用例:</span><span class="metric-value">${unitCases}</span></div>
                    <div class="metric-item"><span class="metric-label">集成测试用例:</span><span class="metric-value">${integrationCases}</span></div>
                    <div class="metric-item"><span class="metric-label">功能测试用例:</span><span class="metric-value">${functionalCases}</span></div>
                    <div class="metric-item"><span class="metric-label">性能测试用例:</span><span class="metric-value">${performanceCases}</span></div>
                    <div class="metric-item"><span class="metric-label">并发测试用例:</span><span class="metric-value">${concurrencyCases}</span></div>
                    <div class="metric-item"><span class="metric-label">总测试用例:</span><span class="metric-value"><strong>${caseTotal}</strong></span></div>
                </div>
                <div class="metric-card">
                    <h3>⚡ 性能指标</h3>
                    ${Object.keys(apiMetrics).length ? Object.entries(apiMetrics).map(([ep, d]) => `<div class='metric-item'><span class='metric-label'>${ep}:</span><span class='metric-value'>${d.responseTime || 'N/A'}</span></div>`).join('') : '<p>无API性能数据</p>'}
                    <div class="metric-item"><span class="metric-label">内存使用率:</span><span class="metric-value">${systemMetrics.memoryUsage || 'N/A'}</span></div>
                    <div class="metric-item"><span class="metric-label">CPU核心数:</span><span class="metric-value">${systemMetrics.cpuCount || 'N/A'}</span></div>
                    <div class="metric-item"><span class="metric-label">负载测试成功率:</span><span class="metric-value">${loadTest.successRate || 'N/A'}</span></div>
                    <div class="metric-item"><span class="metric-label">平均响应时间:</span><span class="metric-value">${loadTest.averageResponseTime || 'N/A'}</span></div>
                </div>
            </div>
        </div>
        <div class="section test-stats-html">
            <div class="section-title">📋 测试执行统计与套件详情</div>
            ${testStatsHtml ? testStatsHtml : '<p>未找到详细测试统计报告。</p>'}
        </div>
        <div class="timestamp">报告生成时间: ${now}</div>
    </div>
</body>
</html>
`;

const outPath = path.join(__dirname, 'metrics-test-report.html');
fs.writeFileSync(outPath, html);
console.log(`✅ 综合测试与质量报告已生成: ${outPath}`); 
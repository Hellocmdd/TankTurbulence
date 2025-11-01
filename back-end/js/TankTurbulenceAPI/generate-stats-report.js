#!/usr/bin/env node

const TestStats = require('./test/test-stats');

console.log('📊 生成API测试统计报告...\n');

const testStats = new TestStats();
const stats = testStats.getStats();

// 显示基本统计信息
console.log('📈 基本统计信息:');
console.log(`   总运行次数: ${stats.totalRuns}`);
console.log(`   总测试次数: ${stats.totalTests}`);
console.log(`   通过测试: ${stats.passedTests}`);
console.log(`   失败测试: ${stats.failedTests}`);
console.log(`   成功率: ${stats.totalTests > 0 ? ((stats.passedTests / stats.totalTests) * 100).toFixed(1) : 0}%`);

// 显示API接口统计
console.log('\n🔗 API接口统计:');
Object.entries(stats.apiStats).forEach(([endpoint, data]) => {
  const successRate = data.calls > 0 ? ((data.success / data.calls) * 100).toFixed(1) : 0;
  console.log(`   ${endpoint}:`);
  console.log(`     总调用: ${data.calls}`);
  console.log(`     成功: ${data.success}`);
  console.log(`     失败: ${data.failed}`);
  console.log(`     成功率: ${successRate}%`);
});

// 显示每日统计
console.log('\n📅 每日统计:');
Object.entries(stats.dailyStats).sort().forEach(([date, data]) => {
  console.log(`   ${date}:`);
  console.log(`     运行次数: ${data.runs}`);
  console.log(`     测试次数: ${data.tests}`);
  console.log(`     通过: ${data.passed}`);
  console.log(`     失败: ${data.failed}`);
});

console.log('\n🎉 统计报告生成完成！'); 
console.log('💡 提示: HTML报告将由CI流程统一生成。');
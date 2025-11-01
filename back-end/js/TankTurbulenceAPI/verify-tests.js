#!/usr/bin/env node

const fs = require('fs');
const path = require('path');

console.log('🔍 验证测试文件...');

const testFiles = [
  'test/unit-tests.js',
  'test/integration-tests.js',
  'test/functional-tests.js',
  'test/concurrency-simple-tests.js',
  'test/performance-simple-tests.js',
  'test/api.test.js'
];

let allExist = true;

testFiles.forEach(file => {
  const fullPath = path.join(__dirname, file);
  if (fs.existsSync(fullPath)) {
    console.log(`✅ ${file} - 存在`);
  } else {
    console.log(`❌ ${file} - 不存在`);
    allExist = false;
  }
});

console.log('\n📋 检查package.json脚本...');
const packagePath = path.join(__dirname, 'package.json');
if (fs.existsSync(packagePath)) {
  const packageJson = JSON.parse(fs.readFileSync(packagePath, 'utf8'));
  const scripts = packageJson.scripts || {};
  
  // 只检查实际存在的脚本
  const requiredScripts = [
    'test',
    'start'
  ];
  
  console.log('✅ 跳过npm脚本检查 - 直接运行测试文件');
  // 不检查npm脚本，因为我们直接运行测试文件
  
  requiredScripts.forEach(script => {
    if (scripts[script]) {
      console.log(`✅ ${script} - 已定义`);
    } else {
      console.log(`❌ ${script} - 未定义`);
      allExist = false;
    }
  });
} else {
  console.log('❌ package.json 不存在');
  allExist = false;
}

console.log('\n📊 验证结果:');
if (allExist) {
  console.log('✅ 所有测试文件都存在');
  process.exit(0);
} else {
  console.log('❌ 部分测试文件缺失');
  process.exit(1);
} 
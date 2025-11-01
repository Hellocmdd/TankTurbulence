# Tank Turbulence API 测试套件

## 概述

本项目包含完整的测试套件，涵盖单元测试、集成测试、功能测试、并发测试和接口测试。所有测试都会生成详细的统计报告和可视化图表。

## 测试类型

### 1. 单元测试 (Unit Tests)
- **文件**: `test/unit-tests.js`
- **目的**: 测试独立的函数和模块
- **特点**: 
  - 使用模拟Redis客户端
  - 测试数据验证函数
  - 测试参数处理函数
  - 快速执行，无需外部依赖

### 2. 集成测试 (Integration Tests)
- **文件**: `test/integration-tests.js`
- **目的**: 测试API与Redis的集成
- **特点**:
  - 测试Redis连接和数据存储
  - 验证数据一致性
  - 测试API响应格式

### 3. 功能测试 (Functional Tests)
- **文件**: `test/functional-tests.js`
- **目的**: 测试完整的业务功能流程
- **特点**:
  - 测试完整的分数提交流程
  - 测试排行榜功能
  - 测试错误处理
  - 测试边界条件

### 4. 并发测试 (Concurrency Tests)
- **文件**: `test/concurrency-tests.js`
- **目的**: 测试API在高并发情况下的表现
- **特点**:
  - 并发分数提交测试
  - 并发排行榜查询测试
  - 混合读写操作测试
  - 压力测试和长时间运行测试

### 5. 接口测试 (API Tests)
- **文件**: `test/api.test.js`
- **目的**: 测试API接口的各种情况
- **特点**:
  - 正常用例测试
  - 异常用例测试
  - 边界条件测试
  - 安全测试

### 6. 性能测试 (Performance Tests)
- **文件**: `test/api-performance-tests.js`
- **目的**: 测试API性能指标
- **特点**:
  - 单接口性能测试
  - 并发性能测试
  - 持续性能监控
  - 性能基准测试

## 运行测试

### 前置条件
1. 确保Node.js已安装
2. 安装依赖: `npm install`
3. 启动Redis服务
4. 启动API服务器: `npm start`

### 运行所有测试
```bash
npm run test:all
```

### 运行特定类型测试
```bash
# 单元测试
npm run test:unit

# 集成测试
npm run test:integration

# 功能测试
npm run test:functional

# 并发测试
npm run test:concurrency

# 性能测试
npm run test:performance

# API接口测试
npm run test:api
```

### 直接使用脚本
```bash
# 运行所有测试
node run-all-tests.js

# 运行特定类型测试
node run-all-tests.js unit
node run-all-tests.js integration
node run-all-tests.js functional
node run-all-tests.js concurrency
node run-all-tests.js performance
node run-all-tests.js api

# 查看帮助
node run-all-tests.js --help
```

### 生成测试报告
```bash
npm run test:report
```

## 测试报告

### 自动生成的报告
- **HTML报告**: `test/test-stats-report.html`
- **统计数据**: `test/test-stats.json`
- **Mochawesome报告**: `test-results/`

### 报告内容
1. **测试趋势图**: 显示每日测试执行情况
2. **API调用统计图**: 显示各接口的调用情况
3. **统计卡片**: 总运行次数、测试次数、通过率等
4. **API接口统计表**: 详细的接口调用统计

### 查看报告
```bash
# 在浏览器中打开HTML报告
open test/test-stats-report.html

# 或者使用Python启动本地服务器
python -m http.server 8000
# 然后访问 http://localhost:8000/test/test-stats-report.html
```

## CI/CD集成

### Jenkins配置
项目已配置Jenkins流水线，会自动运行以下测试：
1. 单元测试
2. 集成测试
3. 功能测试
4. API测试
5. 生成测试报告

### 构建产物
Jenkins会保存以下文件：
- `test-results/` - Mochawesome测试报告
- `test/test-stats-report.html` - 自定义HTML报告
- `test/test-stats.json` - 测试统计数据

## 测试配置

### 超时设置
- 单元测试: 10秒
- 集成测试: 15秒
- 功能测试: 20秒
- 并发测试: 30秒
- 性能测试: 60秒
- API测试: 15秒
- 所有测试: 120秒

### 并发测试配置
- 小规模: 50请求, 5并发
- 中等规模: 100请求, 10并发
- 大规模: 200请求, 20并发
- 压力测试: 500请求, 30并发

## 性能基准

### 响应时间要求
- 健康检查: 平均 < 500ms, 95% < 1秒
- 分数提交: 平均 < 1秒, 95% < 2秒
- 排行榜查询: 平均 < 800ms, 95% < 1.5秒

### 成功率要求
- 并发测试: 95%成功率
- 压力测试: 90%成功率
- 长时间运行: 95%成功率

## 故障排除

### 常见问题

1. **服务器连接失败**
   ```
   确保服务器正在运行: npm start
   检查端口3000是否被占用
   ```

2. **Redis连接失败**
   ```
   确保Redis服务正在运行
   检查Redis配置和连接参数
   ```

3. **测试超时**
   ```
   增加测试超时时间
   检查网络连接和服务器性能
   ```

4. **并发测试失败**
   ```
   检查服务器并发处理能力
   调整并发测试参数
   ```

### 调试模式
```bash
# 启用详细日志
DEBUG=* npm run test:all

# 查看特定测试的详细输出
npx mocha test/unit-tests.js --reporter spec
```

## 扩展测试

### 添加新的测试用例
1. 在相应的测试文件中添加新的测试用例
2. 使用 `testStats.recordTestResult()` 记录结果
3. 使用 `testStats.recordApiCall()` 记录API调用

### 自定义测试配置
修改 `run-all-tests.js` 中的 `testConfigs` 对象来调整测试配置。

### 添加新的测试类型
1. 创建新的测试文件
2. 在 `testConfigs` 中添加配置
3. 在 `package.json` 中添加脚本

## 最佳实践

1. **测试隔离**: 每个测试应该独立运行，不依赖其他测试
2. **数据清理**: 测试后清理测试数据
3. **错误处理**: 测试应该验证错误情况
4. **性能监控**: 定期运行性能测试
5. **报告分析**: 定期分析测试报告，识别问题趋势

## 联系信息

如有问题或建议，请联系开发团队。 
# TankTurbulenceAPI 后端服务与测试体系说明

## 项目简介

TankTurbulenceAPI 是为坦克风暴游戏量身打造的高性能后端服务，基于 Node.js + Express + Redis 构建，具备完善的自动化测试、性能监控、数据清理与 CI/CD 能力。该系统不仅支撑高并发排行榜业务，还通过多层次测试和自动化脚本保障了代码质量与工程可维护性。

---

## 目录结构与核心文件说明

- **server.js**：主服务入口，提供分数提交、排行榜查询、健康检查等 RESTful API，支持测试数据生成与清理。
- **cleanup-test-data.js**：智能测试数据清理脚本，支持批量清理和一键清空排行榜，保障测试环境纯净。
- **simple-coverage.js**：自动化覆盖率采集脚本，集成 nyc 工具，确保 server.js 代码覆盖率真实可查。
- **verify-tests.js**：测试环境完整性检查，自动校验关键测试文件和 npm 脚本。
- **test-coverage.js**：详细覆盖率采集与报告生成，支持多格式输出。
- **run-gitlab-tests.js**：GitLab CI 专用测试执行器，串联单元、集成、功能、并发、性能测试。
- **run-coverage-test.js**：带覆盖率统计的全量测试执行脚本。
- **run-all-tests.js**：一键全量测试，适合本地和 CI 回归。
- **performance-metrics.js**：高并发性能测试与指标采集，生成详尽性能报告。
- **generate-stats-report.js / generate-metrics-test-report.js / generate-metrics-report.js / generate-comprehensive-report.js**：多维度测试与性能报告生成。
- **count-test-cases.js**：自动统计测试用例数量，量化测试覆盖。
- **eslintrc.js**：代码风格与质量保障配置。
- **Jenkinsfile**：Jenkins 流水线自动化配置。
- **.nycrc**：nyc 覆盖率工具配置。
- **package.json / package-lock.json**：依赖与脚本管理。
- **test/**：包含所有单元、集成、功能、性能、并发等自动化测试脚本。

---

## 技术亮点

- **高性能 Express + Redis 架构**：支持高并发排行榜读写，接口响应迅速。
- **多层次自动化测试体系**：单元、集成、功能、性能、并发测试全覆盖，保障业务稳定。
- **智能数据清理与环境自愈**：测试前后自动清理，防止数据污染。
- **自动化覆盖率采集**：nyc 深度集成，server.js 代码覆盖率一目了然。
- **CI/CD 全流程集成**：支持 GitLab CI、Jenkins 等主流平台，自动化测试、构建、部署一体化。
- **高可维护性与可扩展性**：模块化设计，脚本与服务解耦，便于二次开发和运维。

---

## 如何运行与维护

### 1. 启动服务
```bash
npm install
node server.js
```
服务默认监听 3000 端口。

### 2. 提交分数与查询排行榜
- POST `/scores`：提交分数（参数：userId, score）
- GET `/leaderboard`：查询排行榜（支持 userId、limit 参数）
- GET `/health`：健康检查

### 3. 自动化测试
- 单元/集成/功能/性能测试：
  ```bash
  node run-all-tests.js
  ```
- 只跑 API 自动化测试：
  ```bash
  npx mocha test/api.test.js
  ```

### 4. 覆盖率采集
```bash
node simple-coverage.js
# 或
node test-coverage.js
```

### 5. 测试数据清理
```bash
node cleanup-test-data.js --clear-all   # 一键清空排行榜
node cleanup-test-data.js               # 只清理测试用户
```

### 6. CI/CD 集成
- GitLab/Jenkins 自动调用 run-gitlab-tests.js、simple-coverage.js、cleanup-test-data.js 等脚本，实现全流程自动化。

---

## 维护与扩展建议
- 所有脚本均有详细日志与异常处理，便于排查。
- 推荐每次测试前后运行 cleanup-test-data.js，保障环境纯净。
- 可根据业务需求扩展 server.js 的 API 或测试脚本。
- 性能测试与覆盖率报告建议定期归档，便于质量追踪。

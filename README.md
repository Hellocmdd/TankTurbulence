# Tank Turbulence

高性能多人坦克对战平台，集成自动化测试与持续集成，适合教学、竞赛、工程实践等多场景。

## 项目简介
Tank Turbulence 致力于打造一个可扩展、可测、可持续交付的多人坦克对战系统。支持丰富的游戏玩法、排行榜、自动化测试与性能监控，便于团队协作和工程能力提升。


## 主要功能模块
- **游戏核心**：支持单人/双人/AI 对战，丰富地图与坦克类型，物理碰撞与爆炸特效。
- **排行榜系统**：实时统计玩家成绩，支持批量清理测试数据，保障测试环境纯净。
- **自动化测试体系**：涵盖单元、集成、功能、性能、并发、API 测试，测试用例可扩展。
- **性能与指标监控**：自动生成性能报告、覆盖率报告、测试统计与综合指标。
- **持续集成/交付**：集成 GitLab CI/CD，自动化测试、报告与产物归档。

## 技术架构
- **前端**：C++ / Qt，支持本地运行与丰富交互界面。
- **后端**：Node.js / Express，RESTful API，Redis 支持高并发与排行榜。
- **测试**：Mocha / Supertest / NYC，测试与覆盖率一体化。
- **CI/CD**：GitLab Runner 自动化流程。

## 主要目录结构
- `front-end/cpp/TankTurbulenceQT/`：Qt 前端源码
- `back-end/js/TankTurbulenceAPI/`：Node.js 后端与测试脚本
- `documents/`：设计文档、测试报告、周报等

## 后端 API & 前端界面
- **API**：提供健康检查、排行榜、对战数据、测试数据清理等接口，详见 `server.js` 与相关文档。
- **前端**：支持坦克选择、游戏大厅、对战、排行榜、商店等多界面，交互流畅。

## 快速开始
```bash
# 后端启动
cd back-end/js/TankTurbulenceAPI
npm ci
node server.js

# 前端启动
cd front-end/cpp/TankTurbulenceQT
# 用 Qt Creator 或 CMake 构建并运行
```

## 开发与测试
- 后端测试：`node run-gitlab-tests.js`，自动生成覆盖率与报告
- 清理测试数据：`node cleanup-test-data.js`
- 生成性能/综合报告：`node generate-metrics-report.js` 等
- CI/CD：推送代码自动触发测试与报告归档

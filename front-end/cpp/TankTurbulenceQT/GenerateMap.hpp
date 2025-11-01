#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <ctime>
#include <queue>
#include <set>
#include <cmath>
#include <climits>
using namespace std;

struct Point {
    int x, y;
    Point(int x, int y) : x(x), y(y) {}
    bool operator<(const Point& other) const {
        return x < other.x || (x == other.x && y < other.y);
    }
};

// 2x2区域可行走检查
bool is_2x2_walkable(const vector<vector<int>>& maze, int x, int y, int M, int N) {
    if (x < 0 || y < 0 || x >= M - 1 || y >= N - 1)
        return false;

    return maze[x][y] != 0 &&
        maze[x][y + 1] != 0 &&
        maze[x + 1][y] != 0 &&
        maze[x + 1][y + 1] != 0;
}

// 改进的均匀分布线状障碍物
void generate_uniform_linear_obstacles(vector<vector<int>>& maze, int M, int N, int target_walls, mt19937& rng) {
    int walls_created = 0;
    const int MAX_ATTEMPTS = 2000;
    int attempts = 0;

    // 将地图划分为更多网格，确保更均匀分布
    const int GRID_X = 8;
    const int GRID_Y = 10;
    vector<int> grid_walls(GRID_X * GRID_Y, 0);

    // 计算每个网格的目标障碍数
    int walls_per_grid = target_walls / (GRID_X * GRID_Y);
    for (int i = 0; i < GRID_X * GRID_Y; i++) {
        grid_walls[i] = walls_per_grid;
    }

    // 方向数组：水平、垂直
    const int dx[2] = { 0, 1 };
    const int dy[2] = { 1, 0 };

    // 在网格中生成障碍
    for (int grid_idx = 0; grid_idx < GRID_X * GRID_Y; grid_idx++) {
        int grid_i = grid_idx / GRID_Y;
        int grid_j = grid_idx % GRID_Y;

        int start_x = grid_i * M / GRID_X;
        int start_y = grid_j * N / GRID_Y;
        int end_x = min((grid_i + 1) * M / GRID_X, M);
        int end_y = min((grid_j + 1) * N / GRID_Y, N);

        // 跳过起点和终点区域
        if (start_x < 3 && start_y < 3) continue;
        if (end_x > M - 3 && end_y > N - 3) continue;

        int grid_attempts = 0;
        while (grid_walls[grid_idx] > 0 && grid_attempts < 30) {
            grid_attempts++;

            // 在网格内随机选择起点
            uniform_int_distribution<int> dist_x(start_x, end_x - 1);
            uniform_int_distribution<int> dist_y(start_y, end_y - 1);
            int x = dist_x(rng);
            int y = dist_y(rng);

            // 随机选择方向（0=水平，1=垂直）
            int dir = rng() % 2;

            // 随机长度（2-5格），避免长障碍物
            int length = 2 + rng() % 4;

            // 检查是否可以放置
            bool can_place = true;
            int potential_walls = 0;
            for (int step = 0; step < length; step++) {
                int nx = x + step * dx[dir];
                int ny = y + step * dy[dir];

                // 检查边界
                if (nx < 0 || ny < 0 || nx >= M || ny >= N) {
                    can_place = false;
                    break;
                }

                // 检查是否在起点/终点区域
                if (nx < 3 && ny < 3) {
                    can_place = false;
                    break;
                }
                if (nx >= M - 3 && ny >= N - 3) {
                    can_place = false;
                    break;
                }

                // 计算潜在障碍数
                if (maze[nx][ny] == 1) potential_walls++;
            }

            if (!can_place || potential_walls == 0) continue;

            // 放置线状障碍物（单线）
            int line_walls = 0;
            for (int step = 0; step < length; step++) {
                int nx = x + step * dx[dir];
                int ny = y + step * dy[dir];

                if (maze[nx][ny] == 1) {
                    maze[nx][ny] = 0;
                    line_walls++;
                    walls_created++;
                }
            }

            // 更新网格计数
            grid_walls[grid_idx] = max(0, grid_walls[grid_idx] - line_walls);
        }
    }
}

// 2x2连通性检查（BFS）
double check_2x2_connectivity(const vector<vector<int>>& maze, int M, int N,
    vector<vector<bool>>* visited_map = nullptr) {
    vector<vector<bool>> visited(M, vector<bool>(N, false));
    queue<Point> q;
    int total_2x2_cells = 0;
    int accessible_count = 0;

    // 计算所有可能的2x2位置
    for (int i = 0; i < M - 1; i++) {
        for (int j = 0; j < N - 1; j++) {
            if (is_2x2_walkable(maze, i, j, M, N)) {
                total_2x2_cells++;
            }
        }
    }

    // 从起点开始BFS
    if (is_2x2_walkable(maze, 0, 0, M, N)) {
        q.push(Point(0, 0));
        visited[0][0] = true;
        accessible_count++;
    }

    while (!q.empty()) {
        Point p = q.front();
        q.pop();

        // 4个方向移动
        int dx[4] = { 1, -1, 0, 0 };
        int dy[4] = { 0, 0, 1, -1 };

        for (int d = 0; d < 4; d++) {
            int nx = p.x + dx[d];
            int ny = p.y + dy[d];

            // 确保新位置在有效范围内
            if (nx >= 0 && ny >= 0 && nx < M - 1 && ny < N - 1) {
                // 检查是否已访问过
                if (!visited[nx][ny]) {
                    visited[nx][ny] = true;

                    // 检查新位置是否可行走
                    if (is_2x2_walkable(maze, nx, ny, M, N)) {
                        accessible_count++;
                        q.push(Point(nx, ny));
                    }
                }
            }
        }
    }

    if (visited_map) *visited_map = visited;
    return (total_2x2_cells > 0) ? (accessible_count * 100.0 / total_2x2_cells) : 0;
}

// 精确连通性优化（优先处理右下角）
void precise_connectivity_optimization(vector<vector<int>>& maze, int M, int N, mt19937& rng) {
    vector<vector<bool>> visited;
    double connectivity = check_2x2_connectivity(maze, M, N, &visited);

    // 如果已经达到90%，直接返回
    if (connectivity >= 90.0) return;

    // 收集所有未连通的2x2区域
    vector<Point> disconnected;

    for (int i = 0; i < M - 1; i++) {
        for (int j = 0; j < N - 1; j++) {
            if (is_2x2_walkable(maze, i, j, M, N) && !visited[i][j]) {
                disconnected.push_back(Point(i, j));
            }
        }
    }

    // 随机打乱顺序
    shuffle(disconnected.begin(), disconnected.end(), rng);

    // 尝试连接每个未连通区域
    for (const Point& area : disconnected) {
        // 找到最近的连通点
        Point nearest(-1, -1);
        int min_dist = INT_MAX;

        for (int i = 0; i < M - 1; i++) {
            for (int j = 0; j < N - 1; j++) {
                if (visited[i][j]) {
                    int dist = abs(i - area.x) + abs(j - area.y);
                    if (dist < min_dist) {
                        min_dist = dist;
                        nearest = Point(i, j);
                    }
                }
            }
        }

        if (nearest.x == -1) continue;

        // 创建直线路径（水平+垂直）
        int x = area.x;
        int y = area.y;

        // 先水平移动
        int step_y = (nearest.y > y) ? 1 : -1;
        while (y != nearest.y) {
            if (maze[x][y] == 0) maze[x][y] = 1;
            y += step_y;
        }

        // 再垂直移动
        int step_x = (nearest.x > x) ? 1 : -1;
        while (x != nearest.x) {
            if (maze[x][y] == 0) maze[x][y] = 1;
            x += step_x;
        }

        // 重新检查连通性
        connectivity = check_2x2_connectivity(maze, M, N, &visited);
        if (connectivity >= 90.0) break;
    }
}

// 优化后的右下角线状障碍生成（限制最大密度）
void add_right_bottom_linear_obstacles(vector<vector<int>>& maze, int M, int N, int extra_walls, mt19937& rng) {
    int walls_created = 0;
    const int MAX_ATTEMPTS = 500;
    int attempts = 0;

    // 方向数组：水平、垂直
    const int dx[2] = { 0, 1 };
    const int dy[2] = { 1, 0 };

    // 右下角区域边界
    int start_x = M * 3 / 4;
    int start_y = N * 3 / 4;

    // 计算右下角区域最大允许障碍数
    int rb_area = (M - start_x) * (N - start_y);
    int max_rb_walls = rb_area * 0.35; // 右下角最大密度35%

    while (walls_created < extra_walls && attempts < MAX_ATTEMPTS) {
        attempts++;

        // 在右下区域随机选择起点
        uniform_int_distribution<int> dist_x(start_x, M - 3);
        uniform_int_distribution<int> dist_y(start_y, N - 3);
        int x = dist_x(rng);
        int y = dist_y(rng);

        // 检查当前右下角区域障碍密度
        int rb_walls = 0;
        for (int i = start_x; i < M; i++) {
            for (int j = start_y; j < N; j++) {
                if (maze[i][j] == 0) rb_walls++;
            }
        }

        // 如果右下角障碍密度已达上限，提前终止
        if (rb_walls >= max_rb_walls) {
            break;
        }

        // 随机选择方向（0=水平，1=垂直）
        int dir = rng() % 2;

        // 随机长度（2-4格）
        int length = 2 + rng() % 3;

        // 检查是否可以放置
        bool can_place = true;
        for (int step = 0; step < length; step++) {
            int nx = x + step * dx[dir];
            int ny = y + step * dy[dir];

            // 确保在右下角区域内
            if (nx < start_x || ny < start_y || nx >= M - 1 || ny >= N - 1) {
                can_place = false;
                break;
            }
        }

        if (!can_place) continue;

        // 检查是否会形成2x2障碍块
        bool forms_block = false;
        for (int step = 0; step < length; step++) {
            int nx = x + step * dx[dir];
            int ny = y + step * dy[dir];

            // 检查左上、右上、左下、右下四个方向的2x2区域
            if (nx > start_x && ny > start_y) {
                if (maze[nx][ny] == 0 && maze[nx][ny - 1] == 0 &&
                    maze[nx - 1][ny] == 0 && maze[nx - 1][ny - 1] == 0) {
                    forms_block = true;
                    break;
                }
            }
            if (nx < M - 2 && ny < N - 2) {
                if (maze[nx][ny] == 0 && maze[nx][ny + 1] == 0 &&
                    maze[nx + 1][ny] == 0 && maze[nx + 1][ny + 1] == 0) {
                    forms_block = true;
                    break;
                }
            }
        }

        if (forms_block) continue;

        // 放置线状障碍物（单线）
        for (int step = 0; step < length; step++) {
            int nx = x + step * dx[dir];
            int ny = y + step * dy[dir];

            if (maze[nx][ny] == 1) {
                maze[nx][ny] = 0;
                walls_created++;
            }

            if (walls_created >= extra_walls) break;
        }
    }
}

// 移除孤立障碍（不与任何其他障碍相邻）
void remove_isolated_obstacles(vector<vector<int>>& maze, int M, int N) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 0) { // 障碍格子
                bool has_adjacent = false;
                // 检查上方向
                if (i > 0 && maze[i - 1][j] == 0) has_adjacent = true;
                // 检查下方向
                if (i < M - 1 && maze[i + 1][j] == 0) has_adjacent = true;
                // 检查左方向
                if (j > 0 && maze[i][j - 1] == 0) has_adjacent = true;
                // 检查右方向
                if (j < N - 1 && maze[i][j + 1] == 0) has_adjacent = true;

                // 如果四个方向都没有相邻障碍，则移除该障碍
                if (!has_adjacent) {
                    maze[i][j] = 1;
                }
            }
        }
    }
}

// 后处理：打破右下角的块状障碍
void break_block_obstacles_in_right_bottom(vector<vector<int>>& maze, int M, int N, mt19937& rng) {
    // 右下角区域边界
    int start_x = M * 3 / 4;
    int start_y = N * 3 / 4;

    // 遍历右下角区域
    for (int i = start_x; i < M - 1; i++) {
        for (int j = start_y; j < N - 1; j++) {
            // 检查2x2块状障碍
            if (maze[i][j] == 0 && maze[i][j + 1] == 0 &&
                maze[i + 1][j] == 0 && maze[i + 1][j + 1] == 0) {

                // 随机移除其中一个障碍
                uniform_int_distribution<int> dist(0, 3);
                int choice = dist(rng);

                switch (choice) {
                case 0: maze[i][j] = 1; break;
                case 1: maze[i][j + 1] = 1; break;
                case 2: maze[i + 1][j] = 1; break;
                case 3: maze[i + 1][j + 1] = 1; break;
                }
            }
        }
    }
}

// 平衡障碍物密度（全局平衡）
void balance_obstacle_density(vector<vector<int>>& maze, int M, int N, mt19937& rng) {
    // 将地图划分为9个区域
    const int REGIONS_X = 3;
    const int REGIONS_Y = 3;
    vector<int> region_walls(REGIONS_X * REGIONS_Y, 0);
    vector<int> region_area(REGIONS_X * REGIONS_Y, 0);

    // 计算每个区域的障碍数量
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 0) {
                int region_i = i / (M / REGIONS_X);
                int region_j = j / (N / REGIONS_Y);
                int region_idx = region_i * REGIONS_Y + region_j;
                if (region_idx < REGIONS_X * REGIONS_Y) {
                    region_walls[region_idx]++;
                }
            }
        }
    }

    // 计算每个区域的总格子数
    for (int i = 0; i < REGIONS_X; i++) {
        for (int j = 0; j < REGIONS_Y; j++) {
            int start_x = i * M / REGIONS_X;
            int end_x = (i + 1) * M / REGIONS_X;
            int start_y = j * N / REGIONS_Y;
            int end_y = (j + 1) * N / REGIONS_Y;
            region_area[i * REGIONS_Y + j] = (end_x - start_x) * (end_y - start_y);
        }
    }

    // 计算目标密度（整体平均）
    double total_walls = 0;
    double total_area = M * N;
    for (int i = 0; i < REGIONS_X * REGIONS_Y; i++) {
        total_walls += region_walls[i];
    }
    double target_density = total_walls / total_area;

    // 调整每个区域的密度
    for (int region_idx = 0; region_idx < REGIONS_X * REGIONS_Y; region_idx++) {
        double current_density = region_area[region_idx] > 0 ?
            static_cast<double>(region_walls[region_idx]) / region_area[region_idx] : 0;

        // 如果区域密度超过平均密度的1.3倍，移除部分障碍
        if (current_density > target_density * 1.3) {
            int target_walls = static_cast<int>(target_density * 1.1 * region_area[region_idx]);
            int remove_count = region_walls[region_idx] - target_walls;

            if (remove_count > 0) {
                // 收集该区域所有障碍位置
                vector<Point> obstacles;
                int start_x = (region_idx / REGIONS_Y) * (M / REGIONS_X);
                int end_x = min((region_idx / REGIONS_Y + 1) * (M / REGIONS_X), M);
                int start_y = (region_idx % REGIONS_Y) * (N / REGIONS_Y);
                int end_y = min((region_idx % REGIONS_Y + 1) * (N / REGIONS_Y), N);

                for (int i = start_x; i < end_x; i++) {
                    for (int j = start_y; j < end_y; j++) {
                        if (maze[i][j] == 0) {
                            obstacles.push_back(Point(i, j));
                        }
                    }
                }

                // 随机打乱
                shuffle(obstacles.begin(), obstacles.end(), rng);

                // 移除多余障碍
                for (int i = 0; i < min(remove_count, static_cast<int>(obstacles.size())); i++) {
                    Point p = obstacles[i];
                    maze[p.x][p.y] = 1;
                }
            }
        }
    }
}

// 移除孤立障碍块（使用连通分量分析）
void remove_isolated_obstacle_blocks(vector<vector<int>>& maze, int M, int N) {
    vector<vector<bool>> visited(M, vector<bool>(N, false));
    const int dx[4] = { 1, -1, 0, 0 };
    const int dy[4] = { 0, 0, 1, -1 };

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 0 && !visited[i][j]) {
                vector<Point> block;
                queue<Point> q;
                q.push(Point(i, j));
                visited[i][j] = true;
                block.push_back(Point(i, j));

                while (!q.empty()) {
                    Point p = q.front();
                    q.pop();

                    for (int d = 0; d < 4; d++) {
                        int nx = p.x + dx[d];
                        int ny = p.y + dy[d];

                        if (nx >= 0 && nx < M && ny >= 0 && ny < N &&
                            !visited[nx][ny] && maze[nx][ny] == 0) {
                            visited[nx][ny] = true;
                            q.push(Point(nx, ny));
                            block.push_back(Point(nx, ny));
                        }
                    }
                }

                // 如果障碍块很小（小于3个单元）且不靠近边缘，移除它
                if (block.size() <= 3) {
                    bool near_edge = false;
                    for (const Point& p : block) {
                        if (p.x < 3 || p.y < 3 || p.x >= M - 3 || p.y >= N - 3) {
                            near_edge = true;
                            break;
                        }
                    }

                    if (!near_edge) {
                        for (const Point& p : block) {
                            maze[p.x][p.y] = 1;
                        }
                    }
                }
            }
        }
    }
}

vector<vector<int>> Generator(const int M,const int N) {
    const double TARGET_RATIO = 0.6; // 60%可行走区域

    // 初始化随机生成器
    mt19937 rng(static_cast<unsigned int>(time(nullptr)));

    // 创建迷宫矩阵
    vector<vector<int>> maze(M, vector<int>(N, 1)); // 1 = 可行走

    // 确保起点和终点区域畅通
    for (int i = 0; i <= 1; i++) {
        for (int j = 0; j <= 1; j++) {
            maze[i][j] = 2; // 人物区域
            if (M - 1 - i < M && N - 1 - j < N) {
                maze[M - 1 - i][N - 1 - j] = 3; // 终点区域
            }
        }
    }

    // 计算目标障碍数量
    int target_walls = static_cast<int>(M * N * (1.0 - TARGET_RATIO));

    // 阶段1: 均匀生成线状障碍物（使用改进算法）
    generate_uniform_linear_obstacles(maze, M, N, target_walls * 0.85, rng);

    // 阶段2: 在右下区域添加线状障碍（比例降低）
    add_right_bottom_linear_obstacles(maze, M, N, target_walls * 0.10, rng);

    // 阶段3: 平衡障碍物密度（全局平衡）
    balance_obstacle_density(maze, M, N, rng);

    // 阶段4: 精确连通性优化
    precise_connectivity_optimization(maze, M, N, rng);

    // 阶段5: 移除孤立障碍（单个）
    remove_isolated_obstacles(maze, M, N);

    // 阶段6: 移除孤立障碍块（使用连通分量分析）
    remove_isolated_obstacle_blocks(maze, M, N);

    // 阶段7: 打破右下角的块状障碍
    break_block_obstacles_in_right_bottom(maze, M, N, rng);

    // 阶段8: 最终平衡障碍物密度
    balance_obstacle_density(maze, M, N, rng);
    //再次清理一遍孤立障碍块
    remove_isolated_obstacle_blocks(maze, M, N);

    return maze;
}
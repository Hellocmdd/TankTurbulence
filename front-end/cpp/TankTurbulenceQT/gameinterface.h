#ifndef GAMEINTERFACE_H
#define GAMEINTERFACE_H

#include <QWidget>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QKeyEvent>
#include <QLabel>
#include <QTimer>
#include <QTime>
#include <QPushButton>
#include <QVector>
#include "tank.h"
#include "wall.h"
#include "bullet.h"
#include "gameshop.h"
#include <QGraphicsPixmapItem>
#include <QVector>
#include <vector>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSoundEffect>

// 游戏区域尺寸
const int GAME_WIDTH = 1700;
const int GAME_HEIGHT = 980;
const int TILE_SIZE = 12; // 地图瓦片大小（增大砖块尺寸）
const int MAP_WIDTH = GAME_WIDTH/TILE_SIZE;
const int MAP_HEIGHT = GAME_HEIGHT/TILE_SIZE;
// 地图类型枚举
enum MapType {
    JUNGLE = 1,  // 丛林地图
    SNOW = 2     // 雪地地图
};

class GameInterface : public QGraphicsView
{
    Q_OBJECT

public:
    explicit GameInterface(const QString &player1Username, int player1TankType,
                           const QString &player2Username, int player2TankType,
                           GameShop* gameshop,
                           int mapType, bool isSinglePlayer, QWidget *parent = nullptr);
    ~GameInterface();

    void resetGame(const QString &player1Username, int player1TankType,
                   const QString &player2Username, int player2TankType,int mapType);

    void startGame();
    void stopGame();
    void createInnerWalls();  // 新增：生成内部墙壁的函数
    // 新增：延迟结束后处理游戏结束
    void handleGameOverAfterDelay();

    // 物品效果相关
    void loadPlayerItems();
    void handleShopDataUpdated();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void createBullet(Tank* tank, bool isPlayer1);
    void createBounceEffect(const QPointF& position, const QPointF& normal);

public slots:
    void onItemUsed(int playerId, ItemType type, const QString& itemName); // 处理物品使用信号

private slots:
    void gameLoop();
    void onScoreSubmitted(QNetworkReply *reply);
    //void onItemUsed(int playerId, ItemType type, const QString& itemName); // 处理物品使用信号

private:
    bool isSinglePlayerMode;
    GameShop *gameShop;

    //音效相关
    const QString sound_effects[4] = {
        ":/sounds/Attacked-se",
        ":/sounds/Boom-se",
        ":/sounds/Shoot-se",
        ":/sounds/Bounce-se"
    };
    QSoundEffect* attacked, * boom, * shoot, * bounce;

    // 玩家坦克
    Tank* player1Tank;
    Tank* player2Tank;

    QString player1SubmitStatus = "未提交";
    QString player2SubmitStatus = "未提交";

    // 按键集合
    QSet<int> pressedKeysPlayer1;
    QSet<int> pressedKeysPlayer2;

    // 玩家信息
    QString player1Username;
    QString player2Username;
    int player1TankType;
    int player2TankType;
    int currentMapType;  // 新增：当前地图类型

    // 其他成员变量...
    QGraphicsPixmapItem *background;
    QLabel *player1UsernameLabel;
    QLabel *player2UsernameLabel;
    QLabel *player1TankTypeLabel;
    QLabel *player2TankTypeLabel;
    QLabel *player1ScoreLabel;
    QLabel *player2ScoreLabel;
    QLabel *player1HealthLabel;
    QLabel *player2HealthLabel;
    QLabel *mapTypeLabel;  // 新增：地图类型显示标签
    QPushButton *exitButton;
    QPushButton *pauseButton;
    //地图数组
    std::vector<std::vector<int>> maze;
    QGraphicsScene *scene;
    QTimer *gameTimer;
    QLabel *timerLabel;
    QTime gameTime;
    QTimer *countdownTimer;
    bool isCountdownMode;
    int initialTime;
    bool gameRunning;
    QVector<Wall*> walls; // 存储所有墙壁的容器
    QVector<Bullet*> bullets;
    int player1Score = 0;
    int player2Score = 0;
    // 网络相关
    QNetworkAccessManager *networkManager;

    // 内部墙壁位置数据（需手动填充）
    bool wallPositions[MAP_HEIGHT][MAP_WIDTH] = {false};

    // 其他方法
    void createMap();
    void checkCollisions();
    void updateBullets();
    void updateScoreDisplay();
    void submitScores();
    void submitSingleScore(const QString& username, int score);  // 修改了函数声明
    void updateScaledUi();
    QPointF findSafeSpawnNear(const QPointF& preferred, Tank* tank);
    bool isTankDestroyedDelayActive = false;
    QTimer *destroyDelayTimer = nullptr;
    int delaySeconds = 3; // 3秒延迟
    enum GameState { Playing, Paused, GameOver, TankDestroyedDelay };// 新增延迟状态
    GameState gameState;

    void pauseGame();
    void resumeGame();
    void endGame();
    void updateTimerDisplay();
    void checkGameEnd();
    void showGameOverDialog(const QString &message);
    void handleTankDestroyed(Tank* tank , QPointF position);
    void updateHealthDisplay();
    QString getGameOverMessage();

    // 新增地图相关方法
    void loadMapBackground();  // 加载地图背景
    void setupMapWalls();      // 设置地图墙壁

    // AI相关变量
    QTimer *aiTimer;
    QPointF aiTargetPosition;
    int aiDecisionCounter;
    int aiMoveDirection; // 0=前进, 1=后退, 2=左转, 3=右转
    bool aiShouldShoot;
    QVector<QPointF> aiPath;
    int aiPathIndex;

    // AI相关函数
    void updateAI();
    void aiFindPathToPlayer();
    void aiMoveDecision();
    void aiShootDecision();
    void aiExecuteMovement();
    bool aiHasLineOfSight(const QPointF& from, const QPointF& to);

    // 新增AI射击相关成员变量
    int aiShootCooldown;         // 射击冷却计数器
    int aiLastShootTime;         // 上次射击时间
    int shootCooldownMax;        // 最大冷却时间
    bool isAIShootingMode;       // AI射击模式（主动/被动）

    // 新增方法声明
    QPointF predictPlayerPosition(const QPointF& currentPos, qreal currentAngle, qreal timeToImpact);
    bool willBulletHit(QPointF aiPos, qreal aiAngle, QPointF playerPos, qreal playerAngle);
    QMap<ItemType, bool> player1ActiveItems; // 玩家1激活的物品
    QMap<ItemType, bool> player2ActiveItems; // 玩家2激活的物品
    void applySkin(int playerId, const QString& skinName); // 应用皮肤
    void applyPowerUp(int playerId, ItemType type, int duration); // 应用道具

    // 缩放布局：记录基础几何
    QMap<QWidget*, QRect> baseUiGeometries;

signals:
    void backtoMenu();
    void gameFinished();
    void playerItemUpdated();
};

#endif // GAMEINTERFACE_H

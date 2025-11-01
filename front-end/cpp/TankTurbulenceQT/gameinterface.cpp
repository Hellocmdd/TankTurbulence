#include "gameinterface.h"
#include "tank.h"
#include "wall.h"
#include "bullet.h"
#include "GenerateMap.hpp"
#include "explosion.h"
#include "gameshop.h"
#include <QKeyEvent>
#include <QDebug>
#include <QGraphicsRectItem>
#include <QPushButton>
#include <QMessageBox>
#include <qgraphicsscene.h>
#include <QGraphicsScene>
#include <QPalette>
#include <QVector2D>
#include <QRandomGenerator>
#include <QTimer>
#include <QtMath>
#include <cmath>

GameInterface::GameInterface(const QString &player1Username, int player1TankType,
                             const QString &player2Username, int player2TankType, GameShop* gameShop,
                             int mapType, bool isSinglePlayer, QWidget *parent)
    : QGraphicsView(parent), gameRunning(false),
    player1Username(player1Username), player2Username(player2Username),
    player1TankType(player1TankType), player2TankType(player2TankType),currentMapType(mapType),
    player1Tank(nullptr), player2Tank(nullptr),
    gameState(Playing), background(nullptr),
    aiDecisionCounter(0), aiMoveDirection(0), aiShouldShoot(false), aiPathIndex(0),
    aiShootCooldown(0), aiLastShootTime(0), shootCooldownMax(30), isAIShootingMode(true),
    isSinglePlayerMode(isSinglePlayer), gameShop(gameShop)
{
    // 创建游戏场景
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, GAME_WIDTH, GAME_HEIGHT);
    scene->setBackgroundBrush(Qt::black);
    setScene(scene);

    //connect(gameShop, &GameShop::playerDataUpdated, this, &GameInterface::handleShopDataUpdated);
    if(gameShop){
        connect(gameShop, &GameShop::itemUsed, this, &GameInterface::onItemUsed);
    }

    // 初始化分数
    player1Score = 0;
    player2Score = 0;

    // 初始化网络管理器
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished, this, &GameInterface::onScoreSubmitted);

    // 设置视图属性（自适应缩放）
    setMinimumSize(1024, 600);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setAlignment(Qt::AlignCenter);
    setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);
    setTransformationAnchor(QGraphicsView::AnchorViewCenter);

    //音效初始化
    attacked = new QSoundEffect(this);
    attacked->setSource(QUrl("qrc" + sound_effects[0]));
    attacked->setVolume(1.0);
    attacked->setLoopCount(1);
    qDebug() << "Attacked sound:" << attacked->source() << "Status:" << attacked->status();
    
    boom = new QSoundEffect(this);
    boom->setSource(QUrl("qrc" + sound_effects[1]));
    boom->setVolume(1.0);
    boom->setLoopCount(1);
    qDebug() << "Boom sound:" << boom->source() << "Status:" << boom->status();
    
    shoot = new QSoundEffect(this);
    shoot->setSource(QUrl("qrc" + sound_effects[2]));
    shoot->setVolume(1.0);
    shoot->setLoopCount(1);
    qDebug() << "Shoot sound:" << shoot->source() << "Status:" << shoot->status();
    
    bounce = new QSoundEffect(this);
    bounce->setSource(QUrl("qrc" + sound_effects[3]));
    bounce->setVolume(0.7);
    bounce->setLoopCount(1);
    qDebug() << "Bounce sound:" << bounce->source() << "Status:" << bounce->status();

    // 创建游戏计时器
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &GameInterface::gameLoop);

    // 添加计时器显示
    timerLabel = new QLabel(this);
    timerLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid white; padding: 5px; }");
    timerLabel->setGeometry(10, 70, 150, 30);
    timerLabel->setAlignment(Qt::AlignCenter);
    updateTimerDisplay();

    // 初始化倒计时模式
    isCountdownMode = true;
    initialTime = 600; // 10分钟 = 600秒
    gameTime = QTime(0, initialTime / 60, initialTime % 60);

    // 创建倒计时定时器
    countdownTimer = new QTimer(this);
    connect(countdownTimer, &QTimer::timeout, this, [this]()
            {
                gameTime = gameTime.addSecs(-1);
                updateTimerDisplay();
                if (gameTime == QTime(0, 0, 0)) {
                    showGameOverDialog("时间到！游戏结束");
                } });

    if (isSinglePlayerMode) {
        aiTimer = new QTimer(this);
        connect(aiTimer, &QTimer::timeout, this, &GameInterface::updateAI);
    }

    // 添加玩家一信息显示
    player1UsernameLabel = new QLabel(this);
    player1UsernameLabel->setText("玩家一: " + player1Username);
    player1UsernameLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,100); }");
    player1UsernameLabel->setGeometry(10, 10, 200, 30);

    player1TankTypeLabel = new QLabel(this);
    player1TankTypeLabel->setText("坦克类型: " + QString::number(player1TankType));
    player1TankTypeLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,100); }");
    player1TankTypeLabel->setGeometry(10, 40, 200, 30);

    // 添加玩家二信息显示
    player2UsernameLabel = new QLabel(this);
    player2UsernameLabel->setText("玩家二: " + player2Username);
    player2UsernameLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,100); }");
    player2UsernameLabel->setGeometry(GAME_WIDTH - 210, 10, 200, 30);

    player2TankTypeLabel = new QLabel(this);
    player2TankTypeLabel->setText("坦克类型: " + QString::number(player2TankType));
    player2TankTypeLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,100); }");
    player2TankTypeLabel->setGeometry(GAME_WIDTH - 210, 40, 200, 30);

    // 添加得分显示
    player1ScoreLabel = new QLabel(this);
    player1ScoreLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid white; padding: 5px; }");
    player1ScoreLabel->setGeometry(10, 110, 150, 30);
    player1ScoreLabel->setAlignment(Qt::AlignCenter);
    player1ScoreLabel->setText("得分: 0");

    player2ScoreLabel = new QLabel(this);
    player2ScoreLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid white; padding: 5px; }");
    player2ScoreLabel->setGeometry(GAME_WIDTH - 160, 110, 150, 30);
    player2ScoreLabel->setAlignment(Qt::AlignCenter);
    player2ScoreLabel->setText("得分: 0");

    // 添加生命值显示
    player1HealthLabel = new QLabel(this);
    player1HealthLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid white; padding: 5px; }");
    player1HealthLabel->setGeometry(10, 150, 150, 30);
    player1HealthLabel->setAlignment(Qt::AlignCenter);

    player2HealthLabel = new QLabel(this);
    player2HealthLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid white; padding: 5px; }");
    player2HealthLabel->setGeometry(GAME_WIDTH - 160, 150, 150, 30);
    player2HealthLabel->setAlignment(Qt::AlignCenter);

    // 添加退出按钮
    exitButton = new QPushButton("退出游戏", this);
    exitButton->setGeometry(GAME_WIDTH - 100, GAME_HEIGHT - 40, 80, 30);
    connect(exitButton, &QPushButton::clicked, this, [this]()
            { emit backtoMenu(); });

    // 添加暂停/继续按钮
    pauseButton = new QPushButton("暂停", this);
    pauseButton->setGeometry(GAME_WIDTH - 100, 50, 80, 30);
    connect(pauseButton, &QPushButton::clicked, this, [this]()
            {
                if (gameState == Playing) {
                    pauseGame();
                    this->pauseButton->setText("继续");
                } else if (gameState == Paused) {
                    resumeGame();
                    this->pauseButton->setText("暂停");
                } });
    // 添加地图类型显示标签
    mapTypeLabel = new QLabel(this);
    mapTypeLabel->setStyleSheet("color: white; font-size: 16px;");
    mapTypeLabel->setText(QString("地图: ") + (mapType == JUNGLE ? "丛林" : "雪地"));
    mapTypeLabel->setGeometry(10, 120, 120, 30);  // 设定基础几何

    // 记录基础几何用于缩放
    baseUiGeometries[player1UsernameLabel] = player1UsernameLabel->geometry();
    baseUiGeometries[player1TankTypeLabel] = player1TankTypeLabel->geometry();
    baseUiGeometries[player2UsernameLabel] = player2UsernameLabel->geometry();
    baseUiGeometries[player2TankTypeLabel] = player2TankTypeLabel->geometry();
    baseUiGeometries[player1ScoreLabel] = player1ScoreLabel->geometry();
    baseUiGeometries[player2ScoreLabel] = player2ScoreLabel->geometry();
    baseUiGeometries[player1HealthLabel] = player1HealthLabel->geometry();
    baseUiGeometries[player2HealthLabel] = player2HealthLabel->geometry();
    baseUiGeometries[timerLabel] = timerLabel->geometry();
    baseUiGeometries[mapTypeLabel] = mapTypeLabel->geometry();
    baseUiGeometries[exitButton] = exitButton->geometry();
    baseUiGeometries[pauseButton] = pauseButton->geometry();
}

GameInterface::~GameInterface()
{
    stopGame();
}

void GameInterface::updateTimerDisplay()
{
    QString timeText;
    if (isCountdownMode)
    {
        timeText = QString("剩余时间: %1:%2")
                       .arg(gameTime.minute(), 2, 10, QLatin1Char('0'))
                       .arg(gameTime.second(), 2, 10, QLatin1Char('0'));
    }
    else
    {
        timeText = QString("游戏时间: %1:%2")
                       .arg(gameTime.minute(), 2, 10, QLatin1Char('0'))
                       .arg(gameTime.second(), 2, 10, QLatin1Char('0'));
    }
    timerLabel->setText(timeText);
}

void GameInterface::checkGameEnd()
{
    // 如果游戏结束不检查
    if (gameState == GameOver) return;

    bool player1Destroyed = player1Tank && player1Tank->isDestroyed();
    bool player2Destroyed = player2Tank && player2Tank->isDestroyed();

    if (player1Destroyed && player2Destroyed)
    {
        gameState = GameOver; // 添加这行
        showGameOverDialog("双方坦克都被摧毁！平局！");
    }
    else if (player1Destroyed)
    {
        gameState = GameOver; // 添加这行
        showGameOverDialog(player2Username + " 获胜！");
    }
    else if (player2Destroyed)
    {
        gameState = GameOver; // 添加这行
        showGameOverDialog(player1Username + " 获胜！");
    }
    else if (isCountdownMode && gameTime == QTime(0, 0, 0))
    {
        gameState = GameOver; // 添加这行
        showGameOverDialog("时间到！游戏结束");
    }
}
QString GameInterface::getGameOverMessage() {
    if (!player1Tank || player1Tank->isDestroyed()){
        return player2Username + " 获胜！";
    }
    else if (!player2Tank || player2Tank->isDestroyed()){
        return player1Username + " 获胜！";
    }
    else {
        return "时间到！游戏结束";
    }
}

void GameInterface::handleGameOverAfterDelay()
{
    // 设置游戏状态为结束
    gameState = GameOver;
    // 提交分数到后端
    submitScores();
    // 现在可以安全删除坦克
    if (player1Tank && player1Tank->isDestroyed()) {
        scene->removeItem(player1Tank);
        delete player1Tank;
        player1Tank = nullptr;
    }
    if (player2Tank && player2Tank->isDestroyed()) {
        scene->removeItem(player2Tank);
        delete player2Tank;
        player2Tank = nullptr;
    }
    // 获取游戏结束消息
    QString message = getGameOverMessage();
    // 显式触发对话框（延迟处理避免冲突）
    QTimer::singleShot(100, this, [this, message]() {
        showGameOverDialog(message);
    });
}

void GameInterface::showGameOverDialog(const QString &message)
{
    if (gameState != GameOver) return;

    // 停止游戏逻辑
    gameRunning = false;
    gameState = Paused;

    // 使用Qt::QueuedConnection确保对话框在事件循环中处理
    QMetaObject::invokeMethod(this, [this, message]() {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("游戏结束");
        msgBox.setText(message);

        // 添加分数提交状态信息
        QString infoText =
            player1Username + " 得分: " + QString::number(player1Score) + "\n" +
            player2Username + " 得分: " + QString::number(player2Score) + "\n\n" +
            "分数提交状态:\n" +
            player1Username + ": " + player1SubmitStatus + "\n" +
            player2Username + ": " + player2SubmitStatus + "\n\n" +
            "点击确认返回主菜单";

        msgBox.setInformativeText(infoText);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setDefaultButton(QMessageBox::Ok);

        msgBox.setStyleSheet(
            "QMessageBox { background-color: #333; color: white; }"
            "QLabel { color: white; }"
            "QPushButton { background-color: #555; color: white; min-width: 80px; }");

        if (msgBox.exec() == QMessageBox::Ok)
        {
            emit backtoMenu();
        }
    }, Qt::QueuedConnection);
}

void GameInterface::startGame()
{
    if (gameTimer && gameTimer->isActive())
    {
        gameTimer->stop();
    }
    gameRunning = false;
    gameState = Playing;

    gameTime = QTime(0, initialTime / 60, initialTime % 60);
    countdownTimer->start(1000);

    player1Score = 0;
    player2Score = 0;
    player1ScoreLabel->setText("得分: " + QString::number(player1Score));
    player2ScoreLabel->setText("得分: " + QString::number(player2Score));
\
    pressedKeysPlayer1.clear();
    pressedKeysPlayer2.clear();
    qDeleteAll(bullets);
    bullets.clear();
    qDeleteAll(walls);
    walls.clear();

    if (player1Tank)
    {
        scene->removeItem(player1Tank);
        delete player1Tank;
        player1Tank = nullptr;
    }

    if (player2Tank)
    {
        scene->removeItem(player2Tank);
        delete player2Tank;
        player2Tank = nullptr;
    }

    scene->clear();
    // 加载地图背景
    loadMapBackground();

    // 设置地图墙壁（旧静态布局，保留调用以兼容，但随机地图会在下方覆盖）
    setupMapWalls();


    /*if (!background)
    {
        background = new QGraphicsPixmapItem();
    }
    QPixmap bgPixmap(":/images/interfaceback");
    if (!bgPixmap.isNull())
    {
        bgPixmap = bgPixmap.scaled(GAME_WIDTH, GAME_HEIGHT);
        background->setPixmap(bgPixmap);
        scene->addItem(background);
        background->setZValue(-1);
    }
    else
    {
        qDebug() << "Failed to load background image!";
        scene->setBackgroundBrush(Qt::black);
    }*/

    // 加载地图背景
    loadMapBackground();

    // 在创建坦克之前先生成随机地图，避免坦克被后续生成的墙体覆盖
    createMap();

    // 创建玩家一坦克
    switch (player1TankType)
    {
    case 1: // 轻型坦克
        player1Tank = new Tank(8, 5);
        break;
    case 2: // 中型坦克
        player1Tank = new Tank(6, 4);
        break;
    case 3: // 重型坦克
        player1Tank = new Tank(5, 4);
        break;
    default:
        player1Tank = new Tank();
    }
    // 根据地图寻找安全出生点
    scene->addItem(player1Tank);
    player1Tank->setPos(findSafeSpawnNear(QPointF(GAME_WIDTH / 4, GAME_HEIGHT - 100), player1Tank));
    connect(player1Tank, &Tank::destroyed, this, [this, tank = player1Tank](QPointF position)
            { handleTankDestroyed(tank, position); });

    // 创建玩家二坦克
    if (isSinglePlayerMode) {
        // 单人模式：创建AI坦克
        switch (player2TankType) {
        case 1:
            player2Tank = new Tank(8, 5, 100, true); // 新增参数表示AI控制
            break;
        case 2:
            player2Tank = new Tank(6, 4, 100, true);
            break;
        case 3:
            player2Tank = new Tank(5, 4, 100, true);
            break;
        default:
            player2Tank = new Tank(0, 0, 100, true);
        }

        // 启动AI行为定时器
        aiTimer->start(50); // 每50毫秒更新一次AI行为
    }
    else{
        switch (player2TankType){
        case 1:
            player2Tank = new Tank(8, 5, 100, false);
            break;
        case 2:
            player2Tank = new Tank(6, 4, 100, false);
            break;
        case 3:
            player2Tank = new Tank(5, 4, 100, false);
            break;
        default:
            player2Tank = new Tank();
        }
    }
    scene->addItem(player2Tank);
    player2Tank->setPos(findSafeSpawnNear(QPointF(3 * GAME_WIDTH / 4, 100), player2Tank));
    connect(player2Tank, &Tank::destroyed, this, [this, tank = player2Tank](QPointF position)
            { handleTankDestroyed(tank, position); });
    loadPlayerItems();
    bullets.clear();
    updateHealthDisplay();
    gameRunning = true;
    gameTimer->start(16);
}

void GameInterface::handleTankDestroyed(Tank *tank, QPointF position)
{
    // 创建爆炸效果时，传入位置和帧路径列表
    QStringList explosionFrames = {
        ":/images/boom1",
        ":/images/boom2",
        ":/images/boom3",
        ":/images/boom4",
        ":/images/boom5",
        ":/images/boom6",
        ":/images/boom7"
    };
    tank->setVisible(false); //隐藏坦克
    if (boom && boom->status() == QSoundEffect::Ready) {
        boom->play();
    }
    Explosion* explosion = new Explosion(position, explosionFrames);
    scene->addItem(explosion);

    submitScores();

    // 连接爆炸结束信号直接处理游戏结束
    connect(explosion, &Explosion::finished, this, [this, tank]() {
        // 爆炸结束后直接处理游戏结束
        handleGameOverAfterDelay();
    });
    // 设置游戏状态为延迟状态
    gameState = TankDestroyedDelay;
    gameTimer->stop();
    countdownTimer->stop();
}

void GameInterface::updateHealthDisplay()
{
    if (player1Tank)
    {
        QString healthText = "生命值: " + QString::number(player1Tank->getHealth());
        player1HealthLabel->setText(healthText);

        if (player1Tank->getHealth() < 30)
        {
            player1HealthLabel->setStyleSheet("QLabel { color: red; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid red; padding: 5px; }");
        }
        else
        {
            player1HealthLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid white; padding: 5px; }");
        }
    }

    if (player2Tank)
    {
        QString healthText = "生命值: " + QString::number(player2Tank->getHealth());
        player2HealthLabel->setText(healthText);

        if (player2Tank->getHealth() < 30)
        {
            player2HealthLabel->setStyleSheet("QLabel { color: red; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid red; padding: 5px; }");
        }
        else
        {
            player2HealthLabel->setStyleSheet("QLabel { color: white; font-size: 16px; background-color: rgba(0,0,0,150); border: 1px solid white; padding: 5px; }");
        }
    }
}

void GameInterface::stopGame()
{
    // 如果正在播放爆炸效果，不要清除场景
    if (gameState == TankDestroyedDelay) return;

    gameRunning = false;
    gameState = Paused;

    if (countdownTimer && countdownTimer->isActive())
    {
        countdownTimer->stop();
    }

    if (aiTimer && aiTimer->isActive()) {
        aiTimer->stop();
    }

    qDeleteAll(bullets);
    bullets.clear();
    qDeleteAll(walls);
    walls.clear();

    if (player1Tank)
    {
        scene->removeItem(player1Tank);
        delete player1Tank;
        player1Tank = nullptr;
    }

    if (player2Tank)
    {
        scene->removeItem(player2Tank);
        delete player2Tank;
        player2Tank = nullptr;
    }

    scene->clear();
}

void GameInterface::closeEvent(QCloseEvent *event)
{
    if (gameTimer && gameTimer->isActive())
    {
        gameTimer->stop();
    }
    emit gameFinished();
    event->accept();
}

void GameInterface::pauseGame()
{
    gameState = Paused;
    gameTimer->stop();
    countdownTimer->stop();
}

void GameInterface::resumeGame()
{
    gameState = Playing;
    gameTimer->start(16);
    countdownTimer->start();
}

void GameInterface::endGame()
{
    gameState = GameOver;
    gameTimer->stop();
    countdownTimer->stop();
    QMessageBox::information(this, "游戏结束", "游戏已结束！");
    close();
}

void GameInterface::createInnerWalls()
{
    // 根据预设数据生成内部墙壁
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (wallPositions[i][j]) {
                // 创建墙壁，固定为Brick类型，地图类型根据currentMapType决定
                Wall* wall = new Wall(
                    Wall::Brick,  // 固定为砖墙类型
                    (currentMapType == 1) ? Wall::JUNGLE : Wall::SNOW  // 根据currentMapType决定地图类型
                    );
                wall->setPos(j * TILE_SIZE, i * TILE_SIZE);
                scene->addItem(wall);
                walls.append(wall);
            }
        }
    }
}
void GameInterface::createMap()
{
    for (Wall *wall : walls)
    {
        scene->removeItem(wall);
        delete wall;
    }
    walls.clear();

    // 使用随机地图生成器生成内部砖块
    maze = Generator(MAP_HEIGHT, MAP_WIDTH);

    // 根据生成结果放置砖块（0 表示障碍/砖块，1 为可行走）
    for (int i = 0; i < MAP_HEIGHT; i++)
    {
        for (int j = 0; j < MAP_WIDTH; j++)
        {
            // 跳过最外层边界，由下方边框逻辑负责
            if (i == 0 || j == 0 || i == MAP_HEIGHT - 1 || j == MAP_WIDTH - 1) continue;

            if (maze[i][j] == 0)
            {
                Wall *wall = new Wall(Wall::Brick, Wall::SNOW);
                wall->setPos(j * TILE_SIZE, i * TILE_SIZE);
                scene->addItem(wall);
                walls.append(wall);
            }
        }
    }

    /*for (int i = 0; i < MAP_HEIGHT; i++)
    {
        for (int j = 0; j < MAP_WIDTH; j++)
        {
            if (!maze[i][j])
            {
                Wall *wall = new Wall();
                wall->setPos(j*TILE_SIZE,i*TILE_SIZE );
                scene->addItem(wall);
                walls.append(wall);
            }
        }
    }*/

    // 上边界
    for (int x = 0; x < GAME_WIDTH; x += TILE_SIZE)
    {
        Wall *wall = new Wall();
        wall->setPos(x, 0);
        scene->addItem(wall);
        walls.append(wall);
    }

    // 下边界
    for (int x = 0; x < GAME_WIDTH; x += TILE_SIZE)
    {
        Wall *wall = new Wall();
        wall->setPos(x, GAME_HEIGHT - TILE_SIZE);
        scene->addItem(wall);
        walls.append(wall);
    }

    // 左边界
    for (int y = TILE_SIZE; y < GAME_HEIGHT - TILE_SIZE; y += TILE_SIZE)
    {
        Wall *wall = new Wall();
        wall->setPos(0, y);
        scene->addItem(wall);
        walls.append(wall);
    }

    // 右边界
    for (int y = TILE_SIZE; y < GAME_HEIGHT - TILE_SIZE; y += TILE_SIZE)
    {
        Wall *wall = new Wall();
        wall->setPos(GAME_WIDTH - TILE_SIZE, y);
        scene->addItem(wall);
        walls.append(wall);
    }
}

void GameInterface::createBullet(Tank *tank, bool isPlayer1)
{
    qreal tankRotation = tank->rotation();
    qreal gunLength = tank->getGunLength();

    qreal rad = qDegreesToRadians(tankRotation);
    QPointF direction(qSin(rad), -qCos(rad));

    QPointF tankCenter = tank->pos() +
                         QPointF(tank->pixmap().width() / 2,
                                 tank->pixmap().height() / 2);

    Bullet *bullet = new Bullet(tankRotation, isPlayer1);
    qreal bulletRadius = bullet->getRadius();
    qreal safeOffset = gunLength + bulletRadius + 2.0;
    QPointF spawnCenter = tankCenter + direction * safeOffset;

    QRectF bulletRect = bullet->boundingRect();
    bullet->setPos(spawnCenter.x() - bulletRect.width() / 2,
                   spawnCenter.y() - bulletRect.height() / 2);

    scene->addItem(bullet);
    bullets.append(bullet);
}

void GameInterface::createBounceEffect(const QPointF& position, const QPointF& normal)
{
    // 创建反弹粒子效果
    for (int i = 0; i < 8; ++i) {
        QGraphicsEllipseItem* particle = new QGraphicsEllipseItem();
        particle->setRect(0, 0, 3, 3);
        particle->setPos(position);
        particle->setBrush(QBrush(QColor(255, 255, 0, 200))); // 黄色粒子
        particle->setPen(QPen(Qt::NoPen));
        particle->setZValue(15); // 确保在子弹之上
        
        scene->addItem(particle);
        
        // 计算粒子移动方向（垂直于法向量）
        QPointF direction(-normal.y(), normal.x());
        if (i % 2 == 1) {
            direction = -direction; // 交替方向
        }
        
        // 添加一些随机性
        qreal randomAngle = (QRandomGenerator::global()->bounded(60) - 30) * M_PI / 180.0;
        qreal angle = qAtan2(direction.y(), direction.x()) + randomAngle;
        direction = QPointF(qCos(angle), qSin(angle));
        
        // 使用定时器创建动画效果
        QTimer* particleTimer = new QTimer();
        particleTimer->setSingleShot(false);
        particleTimer->setInterval(50); // 50ms间隔
        
        int frame = 0;
        const int maxFrames = 10;
        QPointF velocity = direction * (2.0 + QRandomGenerator::global()->bounded(3)); // 随机速度
        
        connect(particleTimer, &QTimer::timeout, [=]() mutable {
            particle->setPos(particle->pos() + velocity);
            particle->setOpacity(1.0 - (qreal)frame / maxFrames);
            velocity *= 0.9; // 减速
            
            frame++;
            if (frame >= maxFrames) {
                scene->removeItem(particle);
                delete particle;
                particleTimer->deleteLater();
            }
        });
        
        particleTimer->start();
    }
}

void GameInterface::keyPressEvent(QKeyEvent *event)
{
    if (!gameRunning)
        return;
    int key = event->key();

    if (event->isAutoRepeat())
    {
        event->ignore();
        return;
    }

    // 玩家一按键处理 (方向键 + 空格发射)
    if (key == Qt::Key_Left || key == Qt::Key_Right ||
        key == Qt::Key_Up || key == Qt::Key_Down ||
        key == Qt::Key_Space || key == Qt::Key_Escape)
    {
        pressedKeysPlayer1.insert(key);
    }
    // 玩家二按键处理 (WASD + Ctrl发射)
    else if (!isSinglePlayerMode && (key == Qt::Key_A || key == Qt::Key_D ||
             key == Qt::Key_W || key == Qt::Key_S || key == Qt::Key_Control))
    {
        pressedKeysPlayer2.insert(key);
    }

    if (key == Qt::Key_Escape)
    {
        pauseGame();
        return;
    }

    if (key == Qt::Key_Space && player1Tank)
    {
        if (shoot && shoot->status() == QSoundEffect::Ready) {
            shoot->play();
        }
        createBullet(player1Tank, true);
    }

    if (!isSinglePlayerMode && key == Qt::Key_Control && player2Tank)
    {
        if (shoot && shoot->status() == QSoundEffect::Ready) {
            shoot->play();
        }
        createBullet(player2Tank, false);
    }

    event->accept();
}

void GameInterface::keyReleaseEvent(QKeyEvent *event)
{
    if (!gameRunning)
        return;
    int key = event->key();

    if (event->isAutoRepeat())
    {
        event->ignore();
        return;
    }

    if (key == Qt::Key_Left || key == Qt::Key_Right ||
        key == Qt::Key_Up || key == Qt::Key_Down ||
        key == Qt::Key_Space || key == Qt::Key_Escape)
    {
        pressedKeysPlayer1.remove(key);
    }
    else if (!isSinglePlayerMode && (key == Qt::Key_A || key == Qt::Key_D ||
             key == Qt::Key_W || key == Qt::Key_S || key == Qt::Key_Control))
    {
        pressedKeysPlayer2.remove(key);
    }

    event->accept();
}

void GameInterface::gameLoop()
{
    // 如果正在播放爆炸效果，不进行游戏逻辑更新
    if (gameState == GameOver) return;

    if (!gameRunning) return;

    // 玩家一移动处理
    qreal lastRotation1 = player1Tank->rotation();
    QPointF lastTankPos1 = player1Tank->pos();

    if (pressedKeysPlayer1.contains(Qt::Key_Left))
    {
        player1Tank->rotateLeft();
    }
    if (pressedKeysPlayer1.contains(Qt::Key_Right))
    {
        player1Tank->rotateRight();
    }
    if (pressedKeysPlayer1.contains(Qt::Key_Up))
    {
        player1Tank->moveForward();
    }
    if (pressedKeysPlayer1.contains(Qt::Key_Down))
    {
        player1Tank->moveBackward();
    }

    // 保存玩家二/AI坦克的位置和旋转状态
    qreal lastRotation2 = player2Tank->rotation();
    QPointF lastTankPos2 = player2Tank->pos();

    // 玩家二移动处理
    if(!isSinglePlayerMode){
        //qreal lastRotation2 = player2Tank->rotation();
        //QPointF lastTankPos2 = player2Tank->pos();

        if (pressedKeysPlayer2.contains(Qt::Key_A))
        {
            player2Tank->rotateLeft();
        }
        if (pressedKeysPlayer2.contains(Qt::Key_D))
        {
            player2Tank->rotateRight();
        }
        if (pressedKeysPlayer2.contains(Qt::Key_W))
        {
            player2Tank->moveForward();
        }
        if (pressedKeysPlayer2.contains(Qt::Key_S))
        {
            player2Tank->moveBackward();
        }
    }
    // 如果是单人模式，执行AI移动
    else if (isSinglePlayerMode && player2Tank && gameState == Playing) {
        aiExecuteMovement();
    }

    // 碰撞检测
    bool tank1Collided = false;
    bool tank2Collided = false;

    for (Wall *wall : walls)
    {
        if (player1Tank->collidesWithItem(wall))
        {
            tank1Collided = true;
        }
        if (player2Tank->collidesWithItem(wall))
        {
            tank2Collided = true;
        }
    }

    // 如果坦克与墙壁碰撞，回退位置
    if (tank1Collided)
    {
        player1Tank->setPos(lastTankPos1);
        player1Tank->setRotation(lastRotation1);
    }
    if (tank2Collided)
    {
        player2Tank->setPos(lastTankPos2);
        player2Tank->setRotation(lastRotation2);

        // AI碰撞后重新规划路径
        if (isSinglePlayerMode) {
            aiPath.clear();
            aiPathIndex = 0;
        }
    }

    updateBullets();
    checkCollisions();
    //checkGameEnd();
    scene->update();
}

void GameInterface::resetGame(const QString &player1Username, int player1TankType,
                              const QString &player2Username, int player2TankType, int mapType)
{

    // 更新地图类型
    currentMapType = mapType;
    mapTypeLabel->setText(QString("地图: ") + (mapType == JUNGLE ? "丛林" : "雪地"));

    // 更新地图类型
    currentMapType = mapType;
    mapTypeLabel->setText(QString("地图: ") + (mapType == JUNGLE ? "丛林" : "雪地"));

    this->player1Username = player1Username;
    this->player2Username = player2Username;
    this->player1TankType = player1TankType;
    this->player2TankType = player2TankType;

    player1UsernameLabel->setText("玩家一: " + player1Username);
    player2UsernameLabel->setText("玩家二: " + player2Username);
    player1TankTypeLabel->setText("坦克类型: " + QString::number(player1TankType));
    player2TankTypeLabel->setText("坦克类型: " + QString::number(player2TankType));

    startGame();
}

 void GameInterface::loadMapBackground()
{
    if (!background) {
        background = new QGraphicsPixmapItem();
    }

    QString bgPath = (currentMapType == JUNGLE) ? ":/images/interfaceback" : ":/images/interfacesnowback";
    QPixmap bgPixmap(bgPath);

    if (!bgPixmap.isNull()) {
        bgPixmap = bgPixmap.scaled(GAME_WIDTH, GAME_HEIGHT);
        background->setPixmap(bgPixmap);
        scene->addItem(background);
        background->setZValue(-1);
    } else {
        scene->setBackgroundBrush(Qt::black);
    }
}


// 添加地图墙壁设置方法
 void GameInterface::setupMapWalls()
{
    // 清空现有墙壁
    for (auto wall : walls) {
        scene->removeItem(wall);
        delete wall;
    }
    walls.clear();
    memset(wallPositions, false, sizeof(wallPositions));

    // 根据地图类型设置墙壁
    if (currentMapType == JUNGLE) {
        // 丛林地图的墙壁布局
        std::vector<QPoint> wallPixelPoints = {
            QPoint(62, 73), QPoint(71, 73), QPoint(80, 73),QPoint(89, 73),QPoint(98, 73),QPoint(107, 73),QPoint(116, 73),QPoint(125, 73),QPoint(134, 73),QPoint(143, 73),QPoint(152, 73),QPoint(161, 73),QPoint(170, 73),QPoint(179, 73),QPoint(188, 73),QPoint(197, 73),QPoint(206, 73),QPoint(215, 73),QPoint(224, 73),QPoint(233, 73),QPoint(242, 73),
            QPoint(62, 82),QPoint(62, 91),QPoint(62, 100),QPoint(62, 109),QPoint(62, 118),QPoint(62, 127),QPoint(62, 136),QPoint(62, 145),QPoint(62, 154),QPoint(62, 163),QPoint(62, 172),QPoint(62, 181),QPoint(62, 190),QPoint(62, 199),QPoint(62, 208),QPoint(62, 217),QPoint(62, 226),QPoint(62, 235),QPoint(62, 244),QPoint(62, 253),QPoint(62, 262),QPoint(62, 271),QPoint(62, 280),QPoint(62, 289),QPoint(62, 297),QPoint(62, 306),QPoint(62, 315),QPoint(62, 324)

        };
        for(int i=212;i<=428;i+=9){
            wallPixelPoints.push_back(QPoint(i,168));
        }
        for(int i=62;i<=269;i+=9){
            wallPixelPoints.push_back(QPoint(i,324));
        }
        for(int i=168;i<=339;i+=9){
            wallPixelPoints.push_back(QPoint(428,i));
        }
        for(int i=428;i<=671;i+=9){
            wallPixelPoints.push_back(QPoint(i,339));
        }
        for(int i=339;i>=96;i-=9){
            wallPixelPoints.push_back(QPoint(671,i));
        }
        for(int i=671;i>=428;i-=9){
            wallPixelPoints.push_back(QPoint(i,96));
        }
        for(int i=384;i<=474;i+=9){
            wallPixelPoints.push_back(QPoint(185,i));
        }
        for(int i=185;i>=95;i-=9){
            wallPixelPoints.push_back(QPoint(i,474));
        }
        for(int i=474;i<=600;i+=9){
            wallPixelPoints.push_back(QPoint(95,i));
        }
        for(int i=95;i<=446;i+=9){
            wallPixelPoints.push_back(QPoint(i,600));
        }
        for(int i=97;i<=331;i+=9){
            wallPixelPoints.push_back(QPoint(i,685));
        }
        for(int i=685;i<=900;i+=9){
            wallPixelPoints.push_back(QPoint(97,i));
        }
        for(int i=685;i<=775;i+=9){
            wallPixelPoints.push_back(QPoint(331,i));
        }
        for(int i=97;i<=799;i+=9){
            wallPixelPoints.push_back(QPoint(i,900));
        }
        for(int i=291;i<=570;i+=9){
            wallPixelPoints.push_back(QPoint(i,501));
        }
        for(int i=413;i<=683;i+=9){
            wallPixelPoints.push_back(QPoint(570,i));
        }
        for(int i=675;i<=765;i+=9){
            wallPixelPoints.push_back(QPoint(440,i));
        }
        for(int i=440;i<=692;i+=9){
            wallPixelPoints.push_back(QPoint(i,765));
        }
        for(int i=765;i>=495;i-=9){
            wallPixelPoints.push_back(QPoint(692,i));
        }
        for(int i=791;i<=1115;i+=9){
            wallPixelPoints.push_back(QPoint(i,737));
        }
        for(int i=737;i>=404;i-=9){
            wallPixelPoints.push_back(QPoint(1115,i));
        }
        for(int i=872;i<=1115;i+=9){
            wallPixelPoints.push_back(QPoint(i,404));
        }
        for(int i=404;i<=530;i+=9){
            wallPixelPoints.push_back(QPoint(872,i));
        }
        for(int i=479;i<=605;i+=9){
            wallPixelPoints.push_back(QPoint(990,i));
        }
        for(int i=792;i<=990;i+=9){
            wallPixelPoints.push_back(QPoint(i,605));
        }
        for(int i=164;i<=605;i+=9){
            wallPixelPoints.push_back(QPoint(792,i));
        }
        for(int i=792;i<=891;i+=9){
            wallPixelPoints.push_back(QPoint(i,164));
        }
        for(int i=74;i<=164;i+=9){
            wallPixelPoints.push_back(QPoint(891,i));
        }
        for(int i=891;i<=1242;i+=9){
            wallPixelPoints.push_back(QPoint(i,74));
        }
        for(int i=74;i<=290;i+=9){
            wallPixelPoints.push_back(QPoint(1242,i));
        }
        for(int i=907;i<=1087;i+=9){
            wallPixelPoints.push_back(QPoint(i,230));
        }
        for(int i=230;i<=293;i+=9){
            wallPixelPoints.push_back(QPoint(1087,i));
        }
        for(int i=906;i<=1239;i+=9){
            wallPixelPoints.push_back(QPoint(i,880));
        }
        for(int i=502;i<=880;i+=9){
            wallPixelPoints.push_back(QPoint(1239,i));
        }
        for(int i=1239;i<=1311;i+=9){
            wallPixelPoints.push_back(QPoint(i,502));
        }
        for(int i=1327;i<=1408;i+=9){
            wallPixelPoints.push_back(QPoint(i,293));
        }
        for(int i=77;i<=293;i+=9){
            wallPixelPoints.push_back(QPoint(1408,i));
        }
        for(int i=1408;i<=1525;i+=9){
            wallPixelPoints.push_back(QPoint(i,77));
        }
        for(int i=77;i<=626;i+=9){
            wallPixelPoints.push_back(QPoint(1525,i));
        }
        for(int i=1239;i<=1392;i+=9){
            wallPixelPoints.push_back(QPoint(i,414));
        }
        for(int i=414;i<=621;i+=9){
            wallPixelPoints.push_back(QPoint(1392,i));
        }
        for(int i=1328;i<=1598;i+=9){
            wallPixelPoints.push_back(QPoint(i,752));
        }
        for(int i=752;i<=878;i+=9){
            wallPixelPoints.push_back(QPoint(1598,i));
        }
        for(int i=1328;i<=1598;i+=9){
            wallPixelPoints.push_back(QPoint(i,878));
        }

        for (const QPoint &p : wallPixelPoints) {
            int tileX = p.x() / TILE_SIZE;
            int tileY = p.y() / TILE_SIZE;
            if (tileX >= 0 && tileX < MAP_WIDTH && tileY >= 0 && tileY < MAP_HEIGHT) {
                wallPositions[tileY][tileX] = true;
            }
        }
    } else {
        std::vector<QPoint> wallPixelPoints = {
            QPoint(174, 138), QPoint(453, 138), QPoint(597, 129), QPoint(931, 129), QPoint(1048, 120), QPoint(1129, 120), QPoint(1399, 120),
            QPoint(282, 237), QPoint(525, 237),
            QPoint(174, 345), QPoint(399, 336), QPoint(525, 336), QPoint(813, 336), QPoint(976, 328), QPoint(1129, 318), QPoint(1255, 319),
            QPoint(282, 426), QPoint(1399, 372),
            QPoint(165, 499), QPoint(390, 499), QPoint(813, 516), QPoint(1255, 499), QPoint(1399, 499),
            QPoint(300, 607), QPoint(480, 607), QPoint(976, 580), QPoint(1165, 580),
            QPoint(390, 706), QPoint(606, 706), QPoint(676, 680), QPoint(1183, 715), QPoint(1399, 715),
            QPoint(165, 859), QPoint(318, 859),QPoint(507,850),QPoint(804,850),QPoint(894,850),QPoint(1301,850),QPoint(1399,859),QPoint(606, 345)
        };
        for (int y = 706; y >= 345; y -= 9) {
            wallPixelPoints.push_back(QPoint(606, y));
        }
        // (174,138)-(453,138)
        for (int x = 174; x <= 453; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 138));
        }

        // (597,129)-(931,129)
        for (int x = 597; x <= 931; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 129));
        }

        // (1048,120)-(1129,120)
        for (int x = 1048; x <= 1129; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 120));
        }

        // (1129,120)-(1399,120)
        for (int x = 1129; x <= 1399; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 120));
        }

        // (399,336)-(525,336)
        for (int x = 399; x <= 525; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 336));
        }

        // (525,336)-(813,336)
        for (int x = 525; x <= 813; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 336));
        }

        // (165,499)-(390,499)
        for (int x = 165; x <= 390; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 499));
        }

        // (1255,499)-(1399,499)
        for (int x = 1255; x <= 1399; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 499));
        }

        // (300,607)-(480,607)
        for (int x = 300; x <= 480; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 607));
        }

        // (976,580)-(1165,580)
        for (int x = 976; x <= 1165; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 580));
        }

        // (390,706)-(606,706)
        for (int x = 390; x <= 606; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 706));
        }

        // (1183,715)-(1399,715)
        for (int x = 1183; x <= 1399; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 715));
        }

        // (165,859)-(318,859)
        for (int x = 165; x <= 318; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 859));
        }

        // (507,850)-(804,850)
        for (int x = 507; x <= 804; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 850));
        }

        // (804,850)-(894,850)
        for (int x = 804; x <= 894; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 850));
        }

        // (1030,850)-(1301,850)
        for (int x = 1030; x <= 1301; x += 9) {
            wallPixelPoints.push_back(QPoint(x, 850));
        }
        // (174,138)-(174,345)
        for (int y = 138; y <= 345; y += 9) {
            wallPixelPoints.push_back(QPoint(174, y));
        }

        // (282,237)-(282,426)
        for (int y = 237; y <= 426; y += 9) {
            wallPixelPoints.push_back(QPoint(282, y));
        }

        // (976,328)-(976,680)
        for (int y = 328; y <= 680; y += 9) {
            wallPixelPoints.push_back(QPoint(976, y));
        }

        // (1129,120)-(1129,318)
        for (int y = 120; y <= 318; y += 9) {
            wallPixelPoints.push_back(QPoint(1129, y));
        }

        // (525,237)-(525,336)
        for (int y = 237; y <= 336; y += 9) {
            wallPixelPoints.push_back(QPoint(525, y));
        }

        // (813,336)-(813,516)
        for (int y = 336; y <= 516; y += 9) {
            wallPixelPoints.push_back(QPoint(813, y));
        }

        // (804,679)-(804,850)
        for (int y = 679; y <= 850; y += 9) {
            wallPixelPoints.push_back(QPoint(804, y));
        }

        // (1255,319)-(1255,499)
        for (int y = 319; y <= 499; y += 9) {
            wallPixelPoints.push_back(QPoint(1255, y));
        }

        // (1399,120)-(1399,372)
        for (int y = 120; y <= 372; y += 9) {
            wallPixelPoints.push_back(QPoint(1399, y));
        }

        // (1399,499)-(1399,715)
        for (int y = 499; y <= 715; y += 9) {
            wallPixelPoints.push_back(QPoint(1399, y));
        }

        // (1399,715)-(1399,859)
        for (int y = 715; y <= 859; y += 9) {
            wallPixelPoints.push_back(QPoint(1399, y));
        }

        // (165,499)-(165,859)
        for (int y = 499; y <= 859; y += 9) {
            wallPixelPoints.push_back(QPoint(165, y));
        }
        for (const QPoint &p : wallPixelPoints) {
            int tileX = p.x() / TILE_SIZE;
            int tileY = p.y() / TILE_SIZE;
            if (tileX >= 0 && tileX < MAP_WIDTH && tileY >= 0 && tileY < MAP_HEIGHT) {
                wallPositions[tileY][tileX] = true;
            }
        }
    }

    // 创建墙壁对象
    createInnerWalls();
}

void GameInterface::updateBullets()
{
    for (int i = 0; i < bullets.size(); i++)
    {
        Bullet *bullet = bullets[i];
        
        // 检查子弹是否应该被销毁（反弹次数达到上限或速度为零）
        if (bullet->shouldBeDestroyed())
        {
            scene->removeItem(bullet);
            bullets.remove(i);
            delete bullet;
            i--;
            continue;
        }
        
        bullet->move();

        // 检查子弹是否超出边界
        if (bullet->x() < 0 || bullet->x() > GAME_WIDTH ||
            bullet->y() < 0 || bullet->y() > GAME_HEIGHT)
        {
            scene->removeItem(bullet);
            bullets.remove(i);
            delete bullet;
            i--;
        }
    }
}

// 新增：处理物品使用
void GameInterface::onItemUsed(int playerId, ItemType type, const QString& itemName)
{
    if (!gameShop || !player1Tank || !player2Tank) return;

    // 应用皮肤
    if (type >= SKIN_DESERT && type <= SKIN_SNOW) {
        if (playerId == 1) {
            applySkin(1, itemName);
        } else if (playerId == 2) {
            applySkin(2, itemName);
        }
    }
    // 应用道具
    else if (type >= POWERUP_DOUBLE_SCORE && type <= POWERUP_SHIELD) {
        if (playerId == 1) {
            // 道具持续时间根据类型设置
            int duration = 0;
            switch (type) {
            case POWERUP_DOUBLE_SCORE: duration = 180; break;
            case POWERUP_SPEED_BOOST: duration = 180; break;
            case POWERUP_SHIELD: duration = 180; break;
            default: duration = 0;
            }
            applyPowerUp(1, type, duration);
        } else if (playerId == 2) {
            int duration = 0;
            switch (type) {
            case POWERUP_DOUBLE_SCORE: duration = 180; break;
            case POWERUP_SPEED_BOOST: duration = 180; break;
            case POWERUP_SHIELD: duration = 180; break;
            default: duration = 0;
            }
            applyPowerUp(2, type, duration);
        }
    }
}

// 应用皮肤
void GameInterface::applySkin(int playerId, const QString& skinName)
{
    if (playerId == 1 && player1Tank) {
        player1Tank->setCurrentSkin(skinName);
    } else if (playerId == 2 && player2Tank) {
        player2Tank->setCurrentSkin(skinName);
    }
}

void GameInterface::loadPlayerItems()
{
    if (!gameShop || !player1Tank || !player2Tank) return;

    GameShop::PlayerData player1Data = gameShop->player1Data;
    GameShop::PlayerData player2Data = gameShop->player2Data;

    // 应用玩家1的皮肤
    applySkin(1, player1Data.currentSkin);

    // 应用玩家2的皮肤
    applySkin(2, player2Data.currentSkin);

    // 加载玩家1的物品
    player1ActiveItems.clear();
    for (auto type : player1Data.purchasedItems.keys()) {
        for (auto item : player1Data.purchasedItems[type].keys()) {
            if (player1Data.purchasedItems[type][item]) {
                player1ActiveItems[type] = true;
                //applyPowerUp(1, type);
                // 根据道具类型设置默认持续时间
                int duration = 0;
                switch (type) {
                case POWERUP_DOUBLE_SCORE: duration = 180; break; // 15秒双倍积分
                case POWERUP_SPEED_BOOST: duration = 180; break;  // 10秒加速
                case POWERUP_SHIELD: duration = 180; break;      // 20秒护盾
                default: duration = 0;                          // 其他类型默认0（永久生效）
                }
                applyPowerUp(1, type, duration);
            }
        }
    }

    // 加载玩家2的物品
    player2ActiveItems.clear();
    for (auto type : player2Data.purchasedItems.keys()) {
        for (auto item : player2Data.purchasedItems[type].keys()) {
            if (player2Data.purchasedItems[type][item]) {
                player2ActiveItems[type] = true;
                //applyPowerUp(2, type);
                // 根据道具类型设置默认持续时间
                int duration = 0;
                switch (type) {
                case POWERUP_DOUBLE_SCORE: duration = 180; break; // 15秒双倍积分
                case POWERUP_SPEED_BOOST: duration = 180; break;  // 10秒加速
                case POWERUP_SHIELD: duration = 180; break;      // 20秒护盾
                default: duration = 0;                          // 其他类型默认0（永久生效）
                }
                applyPowerUp(2, type, duration);
            }
        }
    }
}

// 新增：处理商店数据更新的槽函数
void GameInterface::handleShopDataUpdated() {
    loadPlayerItems(); // 重新加载玩家物品
    updateHealthDisplay(); // 更新状态显示
}

// 应用道具
void GameInterface::applyPowerUp(int playerId, ItemType type, int duration)
{
    if (playerId == 1 && player1Tank) {
        player1Tank->activatePowerUp(type, duration);
    } else if (playerId == 2 && player2Tank) {
        player2Tank->activatePowerUp(type, duration);
    }
}

void GameInterface::checkCollisions()
{
    for (int i = bullets.size() - 1; i >= 0; i--)
    {
        Bullet *bullet = bullets[i];
        QList<QGraphicsItem *> bulletCollisions = bullet->collidingItems();
        bool bulletHit = false;
        bool bulletHitWall = false;

        for (QGraphicsItem *item : bulletCollisions)
        {
            // 子弹与墙壁碰撞
            if (Wall *wall = dynamic_cast<Wall *>(item))
            {
                if (bullet->canBounce() && !bullet->shouldBeDestroyed())
                {
                    // 改进的反弹物理计算
                    QRectF bulletRect = bullet->boundingRect().translated(bullet->pos());
                    QRectF wallRect = wall->boundingRect().translated(wall->pos());
                    QRectF overlap = bulletRect.intersected(wallRect);

                    // 计算墙壁法向量
                    QPointF normal;
                    if (overlap.width() > overlap.height()) {
                        // 水平碰撞，垂直反弹
                        normal = QPointF(0, (bullet->pos().y() < wall->pos().y()) ? 1 : -1);
                    } else {
                        // 垂直碰撞，水平反弹
                        normal = QPointF((bullet->pos().x() < wall->pos().x()) ? 1 : -1, 0);
                    }

                    // 根据墙壁类型设置不同的反弹参数
                    if (wall->getType() == Wall::Steel) {
                        // 钢铁墙：更高的反弹能量，更少的能量损失
                        bullet->setBounceEnergy(0.9);
                    } else {
                        // 砖墙：标准反弹能量
                        bullet->setBounceEnergy(0.8);
                    }
                    
                    // 播放反弹音效
                    if (bounce && bounce->status() == QSoundEffect::Ready) {
                        bounce->play();
                    }
                    
                    // 创建反弹视觉效果
                    QPointF bouncePos = bullet->pos() + QPointF(bulletRect.width()/2, bulletRect.height()/2);
                    createBounceEffect(bouncePos, normal);
                    
                    // 应用反弹
                    bullet->applyBounce(normal);

                    // 将子弹移出墙壁
                    QPointF bulletCenter = bullet->pos() + QPointF(bulletRect.width()/2, bulletRect.height()/2);
                    QPointF wallCenter = wall->pos() + QPointF(wallRect.width()/2, wallRect.height()/2);
                    QPointF direction = bulletCenter - wallCenter;
                    
                    // 标准化方向向量
                    qreal length = qSqrt(direction.x() * direction.x() + direction.y() * direction.y());
                    if (length > 0) {
                        direction /= length;
                        // 将子弹移动到安全位置
                        QPointF safePos = wallCenter + direction * (wallRect.width()/2 + bulletRect.width()/2 + 2);
                        bullet->setPos(safePos - QPointF(bulletRect.width()/2, bulletRect.height()/2));
                    }

                    bulletHitWall = true;
                }
                else
                {
                    bulletHit = true;
                }
                break;
            }
            // 子弹与坦克碰撞
            if (Tank *tank = dynamic_cast<Tank *>(item))
            {
                if (attacked && attacked->status() == QSoundEffect::Ready) {
                    attacked->play();
                }
                tank->takeDamage(10);
                bulletHit = true;

                // 更新得分
                if (bullet->isPlayer1() && tank == player2Tank)
                {
                    int score = 10;
                    if(player1Tank && player1Tank->activeItems.contains(POWERUP_DOUBLE_SCORE)) score *= 2;
                    player1Score += score;
                    player1ScoreLabel->setText("得分: " + QString::number(player1Score));
                }
                else if (!bullet->isPlayer1() && tank == player1Tank)
                {
                    if(!isSinglePlayerMode){
                        int score = 10;
                        if(player2Tank && player2Tank->activeItems.contains(POWERUP_DOUBLE_SCORE)) score *= 2;
                        player2Score += score;
                        player2ScoreLabel->setText("得分: " + QString::number(player2Score));
                    }
                }
                tank->isDestroyed();
                updateHealthDisplay();
                break;
            }
        }

        if (bulletHit ||
            bullet->x() < -10 || bullet->x() > GAME_WIDTH + 10 ||
            bullet->y() < -10 || bullet->y() > GAME_HEIGHT + 10)
        {
            scene->removeItem(bullet);
            if (!bulletHitWall)
            {
                bullets.remove(i);
                delete bullet;
            }
        }
    }
}


// 提交单个玩家分数的辅助方法
void GameInterface::submitSingleScore(const QString& username, int score)
{
    QJsonObject jsonData;
    jsonData["userId"] = username;
    jsonData["score"] = score;

    QJsonDocument doc(jsonData);
    QByteArray data = doc.toJson();

    // 发送请求到后端
    QNetworkRequest request(QUrl("http://localhost:3000/scores"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    networkManager->post(request, data);
}

// 提交分数到后端
void GameInterface::submitScores()
{
    // 提交玩家1的分数
    player1SubmitStatus = "提交成功";
    submitSingleScore(player1Username, player1Score);

    // 提交玩家2的分数
    player2SubmitStatus = "提交成功";
    submitSingleScore(player2Username, player2Score);

    if(gameShop) gameShop->updateBalanceFromScore(player1Score, player2Score);
}

// 修改onScoreSubmitted方法
void GameInterface::onScoreSubmitted(QNetworkReply *reply)
{
    QString userId = "";
    if (reply->url().toString().contains("scores")) {
        // 从回复中提取用户ID
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            if (obj.contains("userId")) {
                userId = obj["userId"].toString();
            }
        }
    }
    if (reply->error() == QNetworkReply::NoError) {
        qDebug() << "分数提交成功";
        if (userId == player1Username) {
            player1SubmitStatus = "提交成功！";
        } else if (userId == player2Username) {
            player2SubmitStatus = "提交成功！";
        }
    } else {
        qDebug() << "分数提交失败:" << reply->errorString();
        if (userId == player1Username) {
            player1SubmitStatus = "提交失败: " + reply->errorString();
        } else if (userId == player2Username) {
            player2SubmitStatus = "提交失败: " + reply->errorString();
        }
    }
    reply->deleteLater();
}

// AI主更新函数
void GameInterface::updateAI()
{
    if (!gameRunning || gameState != Playing ||
        !player2Tank || player2Tank->isDestroyed() ||
        !player1Tank || player1Tank->isDestroyed()) {
        return;
    }

    // 每10次更新做一次决策
    aiDecisionCounter++;
    if (aiDecisionCounter >= 10) {
        aiDecisionCounter = 0;

        // 1. 路径规划决策
        aiFindPathToPlayer();

        // 2. 移动决策
        aiMoveDecision();

        // 3. 射击决策
        aiShootDecision();
    }

    // 执行移动
    aiExecuteMovement();

    // 执行射击
    if (aiShouldShoot) {
        // 微调角度对准玩家
        QPointF aiPos = player2Tank->pos();
        QPointF playerPos = player1Tank->pos();
        QPointF direction = playerPos - aiPos;
        qreal targetAngle = qRadiansToDegrees(qAtan2(direction.y(), direction.x()));
        player2Tank->setRotation(targetAngle);

        createBullet(player2Tank, false);
        aiShouldShoot = false;
    }
}

// 路径寻找函数 - 使用A*算法寻找路径
void GameInterface::aiFindPathToPlayer()
{
    aiPath.clear();
    aiPathIndex = 0;

    // 简化的路径寻找 - 实际游戏中应使用A*算法
    // 这里我们使用直线路径加一些随机偏移来模拟
    QPointF start = player2Tank->pos();
    QPointF target = player1Tank->pos();

    // 如果可以直接看到玩家，直接使用直线路径
    if (aiHasLineOfSight(start, target)) {
        aiPath.append(target);
        return;
    }

    // 否则创建一条绕行路径
    QPointF direction = target - start;
    qreal distance = QVector2D(direction).length();
    QRandomGenerator *gen = QRandomGenerator::global();

    // 创建2-3个路径点
    int points = gen->bounded(2, 4);

    int attempts = 0;
    while(attempts<10)
    {
        aiPath.clear();
        bool validPath = true;

        for (int i = 1; i <= points; i++) {
            qreal factor = i / static_cast<qreal>(points + 1);
            QPointF waypoint = start + direction * factor;

            // 添加一些随机偏移
            qreal offsetX = gen->bounded(200.0) - 100.0;
            qreal offsetY = gen->bounded(200.0) - 100.0;
            waypoint += QPointF(offsetX, offsetY);

            // 确保路径点在游戏区域内
            waypoint.setX(qBound(50.0, waypoint.x(), GAME_WIDTH - 50.0));
            waypoint.setY(qBound(50.0, waypoint.y(), GAME_HEIGHT - 50.0));

            // 检查路径点是否在墙内
            for (Wall* wall : walls) {
                if (wall->contains(waypoint)) {
                    validPath = false;
                    break;
                }
            }
            if (!validPath) break;
            aiPath.append(waypoint);
        }

        if (validPath) {
            aiPath.append(target);
            return; // 找到有效路径
        }
        //aiPath.append(target);
        attempts++;
    }
}

// 检查是否有视线
bool GameInterface::aiHasLineOfSight(const QPointF& from, const QPointF& to)
{
    // 创建一条从起点到终点的线段
    QLineF line(from, to);

    // 检查线段是否与任何墙壁相交
    for (Wall* wall : walls) {
        QRectF wallRect = wall->boundingRect().translated(wall->pos());
        QLineF wallLine(wallRect.topLeft(), wallRect.bottomRight());
        QPointF intersectionPoint;

        if (line.intersects(wallLine, &intersectionPoint)) {
                return false;
            }
    }

    return true;
}

// AI移动决策
void GameInterface::aiMoveDecision()
{
    if (aiPath.isEmpty()) {
        aiFindPathToPlayer();
    }

    // 如果已经到达当前路径点，移动到下一个
    if (aiPathIndex < aiPath.size()) {
        QPointF currentTarget = aiPath[aiPathIndex];
        QPointF currentPos = player2Tank->pos();

        // 检查是否到达当前路径点
        if (QVector2D(currentTarget - currentPos).length() < 30) {
            aiPathIndex++;
            if (aiPathIndex >= aiPath.size()) {
                aiPathIndex = 0;
                aiPath.clear();
                return;
            }
            currentTarget = aiPath[aiPathIndex];
        }

        // 计算方向
        QPointF direction = currentTarget - currentPos;
        qreal targetAngle = qRadiansToDegrees(qAtan2(direction.y(), direction.x()));

        // 计算当前角度与目标角度的差值
        qreal currentAngle = player2Tank->rotation();
        qreal angleDiff = targetAngle - currentAngle;

        // 标准化角度差到[-180, 180]范围
        while (angleDiff < -180) angleDiff += 360;
        while (angleDiff > 180) angleDiff -= 360;

        // 根据角度差决定移动方向
        if (qAbs(angleDiff) > 30) {
            if (angleDiff > 0) {
                aiMoveDirection = 3; // 右转
            } else {
                aiMoveDirection = 2; // 左转
            }
        } else {
            // 角度接近时前进
            aiMoveDirection = 0; // 前进

            // 如果距离玩家很近，有一定概率后退
            qreal distanceToPlayer = QVector2D(player1Tank->pos() - currentPos).length();
            if (distanceToPlayer < 150 && QRandomGenerator::global()->bounded(100) < 30) {
                aiMoveDirection = 1; // 后退
            }
        }
    }
}

// AI射击决策
void GameInterface::aiShootDecision()
{
    if (!player1Tank || player1Tank->isDestroyed()) {
        aiShouldShoot = false;
        return;
    }

    QPointF aiPos = player2Tank->pos();
    QPointF playerPos = player1Tank->pos();
    int aiHealth = player2Tank->getHealth();
    int playerHealth = player1Tank->getHealth();

    // 计算距离
    qreal distance = QVector2D(playerPos - aiPos).length();

    // 计算角度差
    qreal aiAngle = player2Tank->rotation();
    QPointF direction = playerPos - aiPos;
    qreal targetAngle = qRadiansToDegrees(qAtan2(direction.y(), direction.x()));
    qreal angleDiff = qAbs(targetAngle - aiAngle);
    while (angleDiff > 180) angleDiff = 360 - angleDiff;

    // 冷却时间控制
    aiShootCooldown = qMax(0, aiShootCooldown - 1);

    // 战术模式判断（根据生命值切换主动/被动模式）
    if (aiHealth < 30) {
        isAIShootingMode = false; // 低生命值时转为被动模式
    } else if (playerHealth < 30) {
        isAIShootingMode = true;  // 玩家低生命值时转为激进模式
    }

    // 决定是否射击
    aiShouldShoot = false;

    // 被动模式：优先躲避，较少射击
    if (!isAIShootingMode) {
        // 只有当玩家接近时才射击
        if (distance < 200 && angleDiff < 20 && aiShootCooldown <= 0) {
            aiShouldShoot = (QRandomGenerator::global()->bounded(100) < 40);
            aiShootCooldown = shootCooldownMax;
        }
        return;
    }

    // 主动模式：更积极的射击策略
    if (aiHasLineOfSight(aiPos, playerPos)) {

        // 角度差策略（角度越小越容易射击）
        int temp = 70 + (20 * (20 - angleDiff) / 20);
        int angleWeight = qMin(100, temp);
        if (angleDiff > 20) angleWeight = 20;

        // 距离策略（中等距离射击概率最高）
        int distanceWeight = 0;
        if (distance < 150) distanceWeight = 60;    // 近距离谨慎射击
        else if (distance < 400) distanceWeight = 90; // 中等距离积极射击
        else distanceWeight = 40;                   // 远距离尝试射击

        // 健康状态策略
        int healthWeight = aiHealth > 50 ? 100 : (aiHealth * 2);

        // 综合概率计算
        int finalProbability = (angleWeight + distanceWeight + healthWeight) / 3;
        finalProbability = qMin(100, qMax(20, finalProbability)); // 限制在20-100之间

        // 随机触发射击
        if (angleDiff < 30 && aiShootCooldown <= 0 &&
            QRandomGenerator::global()->bounded(100) < finalProbability) {
            aiShouldShoot = true;
            aiShootCooldown = shootCooldownMax;
            aiLastShootTime = QTime::currentTime().msec();
        }
    }

    // 战术性盲射（增加随机性和策略性）
    if (aiShootCooldown <= 0 && QRandomGenerator::global()->bounded(100) < 5) {
        aiShouldShoot = true;
        aiShootCooldown = shootCooldownMax / 2;
    }
}

// 执行AI移动
void GameInterface::aiExecuteMovement()
{
    if (!player2Tank) return;

    // 保存当前位置和旋转状态
    QPointF originalPos = player2Tank->pos();
    qreal originalRotation = player2Tank->rotation();

    switch (aiMoveDirection) {
    case 0: // 前进
        player2Tank->moveForward();
        break;
    case 1: // 后退
        player2Tank->moveBackward();
        break;
    case 2: // 左转
        player2Tank->rotateLeft();
        break;
    case 3: // 右转
        player2Tank->rotateRight();
        break;
    }

    // 检查是否与墙壁碰撞
    bool collided = false;
    for (Wall* wall : walls) {
        if (player2Tank->collidesWithItem(wall)) {
            collided = true;
            break;
        }
    }

    // 如果发生碰撞，回退到原始位置
    if (collided) {
        player2Tank->setPos(originalPos);
        player2Tank->setRotation(originalRotation);

        // 重新规划路径
        aiPath.clear();
        aiPathIndex = 0;
        aiFindPathToPlayer();

        // 随机选择新方向
        aiMoveDirection = QRandomGenerator::global()->bounded(4);
    }

}

QPointF GameInterface::predictPlayerPosition(const QPointF& currentPos, qreal currentAngle, qreal timeToImpact)
{
    // 假设玩家坦克速度为5像素/帧
    const qreal playerSpeed = 5.0;
    qreal distance = playerSpeed * timeToImpact;
    qreal rad = qDegreesToRadians(currentAngle);

    qreal dx = distance * qSin(rad);
    qreal dy = -distance * qCos(rad);

    return currentPos + QPointF(dx, dy);
}

// 检查子弹是否能命中预测位置
bool GameInterface::willBulletHit(QPointF aiPos, qreal aiAngle, QPointF playerPos, qreal playerAngle)
{
    // 子弹速度
    const qreal bulletSpeed = 15.0;
    // 坦克速度
    const qreal tankSpeed = 5.0;

    // 计算子弹到达玩家当前位置的时间
    qreal distance = QVector2D(playerPos - aiPos).length();
    if (distance < 10) return true; // 距离太近直接命中

    qreal timeToImpact = distance / bulletSpeed;

    // 预测玩家移动后的位置
    QPointF predictedPos = predictPlayerPosition(playerPos, playerAngle, timeToImpact);

    // 计算AI到预测位置的角度
    QPointF direction = predictedPos - aiPos;
    qreal predictedAngle = qRadiansToDegrees(qAtan2(direction.y(), direction.x()));
    qreal angleDiff = qAbs(predictedAngle - aiAngle);
    while (angleDiff > 180) angleDiff = 360 - angleDiff;

    // 角度差小于10度认为可以命中
    return angleDiff < 10;
}

void GameInterface::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
    if (scene) {
        fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    }
    updateScaledUi();
}

void GameInterface::updateScaledUi()
{
    if (baseUiGeometries.isEmpty()) return;

    const qreal viewW = viewport()->width();
    const qreal viewH = viewport()->height();
    const qreal scale = qMin(viewW / (qreal)GAME_WIDTH, viewH / (qreal)GAME_HEIGHT);
    const qreal dispW = GAME_WIDTH * scale;
    const qreal dispH = GAME_HEIGHT * scale;
    const qreal marginX = (viewW - dispW) / 2.0;
    const qreal marginY = (viewH - dispH) / 2.0;

    auto applyGeom = [&](QWidget *w) {
        if (!w || !baseUiGeometries.contains(w)) return;
        QRect r = baseUiGeometries[w];
        int x = qRound(marginX + r.x() * scale);
        int y = qRound(marginY + r.y() * scale);
        int ww = qRound(r.width() * scale);
        int hh = qRound(r.height() * scale);
        w->setGeometry(x, y, ww, hh);
    };

    // 位置缩放
    applyGeom(player1UsernameLabel);
    applyGeom(player1TankTypeLabel);
    applyGeom(player2UsernameLabel);
    applyGeom(player2TankTypeLabel);
    applyGeom(player1ScoreLabel);
    applyGeom(player2ScoreLabel);
    applyGeom(timerLabel);
    applyGeom(mapTypeLabel);
    applyGeom(player1HealthLabel);
    applyGeom(player2HealthLabel);
    applyGeom(exitButton);
    applyGeom(pauseButton);

    // 字体/样式缩放（避免覆盖生命值颜色逻辑，不修改两侧生命值样式）
    int px = qMax(10, (int)qRound(16 * scale));
    int paddingPx = qMax(2, (int)qRound(5 * scale));

    auto setInfoLabelStyle = [&](QLabel *lbl) {
        if (!lbl) return;
        lbl->setStyleSheet(QString("QLabel { color: white; font-size: %1px; background-color: rgba(0,0,0,100); }").arg(px));
    };
    auto setBoxLabelStyle = [&](QLabel *lbl) {
        if (!lbl) return;
        lbl->setStyleSheet(QString("QLabel { color: white; font-size: %1px; background-color: rgba(0,0,0,150); border: 1px solid white; padding: %2px; }").arg(px).arg(paddingPx));
    };

    setInfoLabelStyle(player1UsernameLabel);
    setInfoLabelStyle(player1TankTypeLabel);
    setInfoLabelStyle(player2UsernameLabel);
    setInfoLabelStyle(player2TankTypeLabel);
    mapTypeLabel->setStyleSheet(QString("color: white; font-size: %1px;").arg(px));

    setBoxLabelStyle(player1ScoreLabel);
    setBoxLabelStyle(player2ScoreLabel);
    setBoxLabelStyle(timerLabel);

    // 按钮字体缩放
    auto scaleButtonFont = [&](QPushButton *btn) {
        if (!btn) return;
        QFont f = btn->font();
        f.setPointSizeF(qMax<qreal>(9.0, 12.0 * scale));
        btn->setFont(f);
    };
    scaleButtonFont(exitButton);
    scaleButtonFont(pauseButton);
}

QPointF GameInterface::findSafeSpawnNear(const QPointF& preferred, Tank* tank)
{
    if (!tank) return preferred;

    const QRectF tankLocalRect = tank->boundingRect();
    const QSizeF tankSize = tankLocalRect.size();

    auto isSafeAt = [&](const QPointF& topLeft) -> bool {
        // 限制在可视区域内
        if (topLeft.x() < 0 || topLeft.y() < 0) return false;
        if (topLeft.x() + tankSize.width() > GAME_WIDTH) return false;
        if (topLeft.y() + tankSize.height() > GAME_HEIGHT) return false;

        QRectF tankWorldRect(topLeft, tankSize);
        for (Wall* wall : walls) {
            if (!wall) continue;
            QRectF wallRect = wall->boundingRect().translated(wall->pos());
            if (tankWorldRect.intersects(wallRect)) return false;
        }
        return true;
    };

    // 首选点对齐到网格附近
    QPointF candidate(
        qBound<qreal>(0, preferred.x(), GAME_WIDTH - tankSize.width()),
        qBound<qreal>(0, preferred.y(), GAME_HEIGHT - tankSize.height()));
    if (isSafeAt(candidate)) return candidate;

    // 以 TILE_SIZE 为步长进行环形扩散搜索
    const int maxRadius = 600; // 像素
    for (int r = TILE_SIZE; r <= maxRadius; r += TILE_SIZE) {
        for (int dx = -r; dx <= r; dx += TILE_SIZE) {
            int dyTop = -r;
            int dyBot = r;
            QPointF c1(candidate.x() + dx, candidate.y() + dyTop);
            QPointF c2(candidate.x() + dx, candidate.y() + dyBot);
            if (isSafeAt(c1)) return c1;
            if (isSafeAt(c2)) return c2;
        }
        for (int dy = -r + TILE_SIZE; dy <= r - TILE_SIZE; dy += TILE_SIZE) {
            int dxLeft = -r;
            int dxRight = r;
            QPointF c3(candidate.x() + dxLeft, candidate.y() + dy);
            QPointF c4(candidate.x() + dxRight, candidate.y() + dy);
            if (isSafeAt(c3)) return c3;
            if (isSafeAt(c4)) return c4;
        }
    }

    // 退化：返回左上安全边距处
    QPointF fallback(TILE_SIZE * 2, TILE_SIZE * 2);
    if (isSafeAt(fallback)) return fallback;
    return QPointF(0, 0);
}

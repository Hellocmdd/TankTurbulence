#include "mainwindow.h"
#include "tankselection.h"
#include "singleIDinput.h"
#include "doubleIDinput.h"

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent),
    tankSelection(nullptr), gameInterface(nullptr),doubleIDInput(nullptr),singleIDInput(nullptr)
{
    BgmPlayer = new QMediaPlayer(this);
    BgmPlayer->setSource(QUrl(mainmenu));
    audio = new QAudioOutput(this);
    audio->setVolume(1.0);
    BgmPlayer->setAudioOutput(audio);
    BgmPlayer->setLoops(QMediaPlayer::Infinite);

    // 设置窗口大小和标题
    setWindowTitle("坦克大决战");
    setMinimumSize(800, 600);

    // 创建堆栈窗口
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    // 创建各个界面
    pattern = new Pattern(); // 模式选择界面
    mainMenu = new MainMenu();
    tankSelection = new TankSelection();
    shopInterface = new GameShop();
    leaderboardInterface = new Leaderboard();
    singleIDInput = new SingleIDInput(); // 单人输入界面
    doubleIDInput = new DoubleIDInput(); // 双人输入界面

    // 添加界面到堆栈
    stackedWidget->addWidget(pattern); // 模式选择作为第一个界面
    stackedWidget->addWidget(singleIDInput);
    stackedWidget->addWidget(doubleIDInput);
    stackedWidget->addWidget(mainMenu);
    stackedWidget->addWidget(tankSelection);
    stackedWidget->addWidget(shopInterface);
    stackedWidget->addWidget(leaderboardInterface);

    // 初始显示模式选择界面
    stackedWidget->setCurrentWidget(pattern);

    // 连接模式选择信号
    connect(pattern, &Pattern::selectSingle, this, [this]() {
        currentGameMode = SinglePlayer;
        showSingleIDInput();
    });
    connect(pattern, &Pattern::selectDouble, this, [this]() {
        currentGameMode = DoublePlayer;
        showDoubleIDInput();
    });

    connect(singleIDInput, &SingleIDInput::nextStep, this, &MainWindow::showMainMenu);
    connect(singleIDInput, &SingleIDInput::backToPattern, this, &MainWindow::backToPatternSelection);

    connect(doubleIDInput, &DoubleIDInput::nextStep, this, &MainWindow::showMainMenu);
    connect(doubleIDInput, &DoubleIDInput::backToPattern, this, &MainWindow::backToPatternSelection);

    // 连接信号槽
    connect(mainMenu, &MainMenu::startGame, [this]() {
        BgmPlayer->setSource(QUrl(selection));
        stackedWidget->setCurrentWidget(tankSelection);
        BgmPlayer->play();
    });
    connect(mainMenu, &MainMenu::openShop, [this]() {
        BgmPlayer->setSource(QUrl(merchant));
        stackedWidget->setCurrentWidget(shopInterface);
        BgmPlayer->play();
    });
    connect(mainMenu, &MainMenu::openLeaderboard, [this]() {
        BgmPlayer->setSource(QUrl(leaderboard));
        stackedWidget->setCurrentWidget(leaderboardInterface);
        BgmPlayer->play();
    });
    connect(mainMenu, &MainMenu::backToPattern, this, &MainWindow::backToPatternSelection); // 主菜单返回按钮

    // 连接商店返回信号
    connect(shopInterface, &GameShop::backToMainMenu, [this]() {
        BgmPlayer->setSource(QUrl(mainmenu));
        stackedWidget->setCurrentWidget(mainMenu);
        updateTankSelectionWithPlayerData(1, shopInterface->player1Data);
        updateTankSelectionWithPlayerData(2, shopInterface->player2Data);
        updateGameInterfaceWithShopData();
        BgmPlayer->play();
    });

    // 连接排行榜返回信号
    connect(leaderboardInterface, &Leaderboard::backToMainMenu, [this]() {
        BgmPlayer->setSource(QUrl(mainmenu));
        stackedWidget->setCurrentWidget(mainMenu);
        BgmPlayer->play();
    });

    connect(tankSelection, &TankSelection::startPreparation,this,&MainWindow::startGameWithSelection);
    connect(tankSelection, &TankSelection::backToMainMenu, [this]() {
        BgmPlayer->setSource(QUrl(mainmenu));
        stackedWidget->setCurrentWidget(mainMenu);
        BgmPlayer->play();
    });

    BgmPlayer->play();
}

void MainWindow::showTankSelection()
{
    // 重置坦克选择界面
    tankSelection->resetSelection();

    // 从商店获取最新数据
    if (shopInterface) {
        tankSelection->setPlayerData(shopInterface->player1Data, shopInterface->player2Data);
    }

    // 确保坦克选择界面已创建
    if (!tankSelection) {
        tankSelection = new TankSelection();
        stackedWidget->addWidget(tankSelection);

        // 连接坦克选择界面的信号
        connect(tankSelection, &TankSelection::backToMainMenu, this, [this](){
            //cleanGameInterface();
            stackedWidget->setCurrentWidget(mainMenu);
        });
        connect(tankSelection, &TankSelection::startPreparation, this, &MainWindow::startGameWithSelection);
    }

    // 切换到坦克选择界面
    stackedWidget->setCurrentWidget(tankSelection);

    // 如果需要，可以在这里添加额外的初始化代码
    // 例如：tankSelection->resetSelection();
}

// 显示单人输入界面
void MainWindow::showSingleIDInput()
{
    stackedWidget->setCurrentWidget(singleIDInput);
}

// 显示双人输入界面
void MainWindow::showDoubleIDInput()
{
    stackedWidget->setCurrentWidget(doubleIDInput);
}

// 显示主菜单界面
void MainWindow::showMainMenu()
{
    // 保存用户名
    if (stackedWidget->currentWidget() == singleIDInput) {
        player1Username = singleIDInput->getUsername();
        player2Username = "AI Player"; // 单人模式时玩家2为AI
    }
    if (stackedWidget->currentWidget() == doubleIDInput) {
        player1Username = doubleIDInput->getPlayer1Username();
        player2Username = doubleIDInput->getPlayer2Username();
    }

    stackedWidget->setCurrentWidget(mainMenu);
}

// 返回模式选择界面
void MainWindow::backToPatternSelection()
{
    stackedWidget->setCurrentWidget(pattern);
}

void MainWindow::startGameWithSelection()
{
    qDebug() << "startGameWithSelection called!";
    if (!tankSelection) return;

    // 获取用户选择
    int tankType1 = tankSelection->getPlayer1TankType();
    int tankType2 = tankSelection->getPlayer2TankType();

    // 清理之前的游戏界面（如果存在）
    if (gameInterface) {
        // 断开所有与游戏界面的连接
        disconnect(gameInterface, nullptr, this, nullptr);
        gameInterface->stopGame();
        // 从堆栈中移除并销毁
        stackedWidget->removeWidget(gameInterface);
        //delete gameInterface;
        gameInterface->deleteLater();
        gameInterface = nullptr;
    }

    // 获取选择的地图类型
    int selectedMapType = tankSelection->getSelectedMapType();

    // 根据模式创建游戏界面
    if (currentGameMode == SinglePlayer) {
        // 单人模式：玩家1 vs AI
        QString username1 = singleIDInput->getUsername();
        gameInterface = new GameInterface(username1, tankType1, "AI Player", tankType2, shopInterface, selectedMapType, true); // 新增参数表示单人模式
    } else {
        // 双人模式：玩家1 vs 玩家2
        QString username1 = doubleIDInput->getPlayer1Username();
        QString username2 = doubleIDInput->getPlayer2Username();
        gameInterface = new GameInterface(username1, tankType1, username2, tankType2, shopInterface, selectedMapType, false);
    }

    stackedWidget->addWidget(gameInterface); // 现在添加到堆栈

    // 在MainWindow构造函数中连接信号
    connect(shopInterface, &GameShop::playerDataUpdated, gameInterface, &GameInterface::handleShopDataUpdated);
    connect(shopInterface, &GameShop::itemUsed, gameInterface, &GameInterface::onItemUsed);
    connect(gameInterface, &GameInterface::gameFinished, this, [this](){
        BgmPlayer->setSource(QUrl(mainmenu));
        stackedWidget->setCurrentWidget(mainMenu);
        BgmPlayer->play();
    });

    // 连接游戏界面的返回主菜单信号
    connect(gameInterface, &GameInterface::backtoMenu, this, [this]() {
        BgmPlayer->setSource(QUrl(mainmenu));
        audio->setVolume(1.0);
        stackedWidget->setCurrentWidget(mainMenu);
        BgmPlayer->play();
    });

    // 切换到游戏界
    stackedWidget->setCurrentWidget(gameInterface);
    switch (selectedMapType) {
    case 2: {
        BgmPlayer->setSource(QUrl(snow));
        break;
    }
    case 1: {
        BgmPlayer->setSource(QUrl(forest));
        break;
    }
    }
    audio->setVolume(0.25);
    BgmPlayer->play();
    gameInterface->startGame();
}

void MainWindow::backToMainMenu()
{
    // 实现返回主菜单的逻辑
    qDebug() << "Returning to main menu";
    tankSelection->hide();
    // 这里显示主菜单界面
}

void MainWindow::updateTankSelectionWithPlayerData(int playerId, GameShop::PlayerData data) {
    if (playerId == 1) {
        player1Data = data;
    } else {
        player2Data = data;
    }
    if (tankSelection) {
        tankSelection->setPlayerData(player1Data, player2Data);
    }
}

void MainWindow::updateGameInterfaceWithShopData() {
    if (gameInterface && shopInterface) {
        // 通知游戏界面更新数据
        gameInterface->handleShopDataUpdated();
    }
}

MainWindow::~MainWindow()
{
    // 清理资源
    delete mainMenu;
    delete tankSelection;
    delete shopInterface;
    delete leaderboardInterface;
    delete BgmPlayer;
    delete audio;
}

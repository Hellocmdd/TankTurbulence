#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QAudioOutput>
#include <QMediaPlayer>
#include "mainmenu.h"
#include "tankselection.h"
#include "gameshop.h"
#include "leaderboard.h"
#include "gameinterface.h"
#include "patternselect.h"
#include "singleIDinput.h"
#include "doubleIDinput.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    enum GameMode { SinglePlayer, DoublePlayer };

public slots:
    void showTankSelection();
    void startGameWithSelection();
    void backToMainMenu();
    void backToPatternSelection();

    void showSingleIDInput();
    void showDoubleIDInput();
    void showMainMenu();
    void updateTankSelectionWithPlayerData(int playerID, GameShop::PlayerData data);
    void updateGameInterfaceWithShopData();

private:
    QStackedWidget *stackedWidget;
    Pattern *pattern;
    MainMenu *mainMenu;
    TankSelection *tankSelection;
    GameShop *shopInterface;
    Leaderboard *leaderboardInterface;
    GameInterface *gameInterface;
    SingleIDInput *singleIDInput; // 单人输入界面
    DoubleIDInput *doubleIDInput; // 双人输入界面

    QString player1Username;   // 存储玩家1用户名
    QString player2Username;   // 存储玩家2用户名
    GameMode currentGameMode; // 新增：存储当前游戏模式
    GameShop::PlayerData player1Data; // 新增：存储玩家数据
    GameShop::PlayerData player2Data; // 新增：存储玩家数据

    void setupStackedWidget();

    //BGM
    QString mainmenu = "qrc:/sounds/MainMenu-bgm";
    QString merchant = "qrc:/sounds/Merchant-bgm";
    QString forest = "qrc:/sounds/Forest-bgm";
    QString snow = "qrc:/sounds/Snow-bgm";
    QString leaderboard = "qrc:/sounds/Leaderboard-bgm";
    QString selection = "qrc:/sounds/Selection-bgm";
    QMediaPlayer* BgmPlayer;
    QAudioOutput* audio;
};
#endif // MAINWINDOW_H



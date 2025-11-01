#ifndef TANKSELECTION_H
#define TANKSELECTION_H

#include <QWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include "gameshop.h"

class TankSelection : public QWidget
{
    Q_OBJECT

public:
    explicit TankSelection(QWidget *parent = nullptr);
    int getPlayer1TankType();
    int getPlayer2TankType();
    int getSelectedMapType();  // 新增：获取选择的地图类型
    void resetSelection();
    void setPlayerData(const GameShop::PlayerData& player1Data, const GameShop::PlayerData& player2Data);
    void updateUI();

protected:
    void resizeEvent(QResizeEvent *event) override;

signals:
    void backToMainMenu();  // 返回主菜单信号
    void startPreparation(); // 开始游戏准备

private:
    // 玩家1控件
    QComboBox *player1TankSelector;

    // 玩家2控件
    QComboBox *player2TankSelector;

    GameShop::PlayerData player1Data;
    GameShop::PlayerData player2Data;

    // 地图选择控件
    QComboBox *mapSelector;  // 新增：地图选择器

    QPushButton *confirmButton;
    QPushButton *backButton;
    QLabel *backgroundLabel;
    QFrame *overlay;

    void initTankSelector(QComboBox* selector, const GameShop::PlayerData& playerData);
    void applySkinToTankSelector(QComboBox* selector, const QString& skinName);
};

#endif // TANKSELECTION_H

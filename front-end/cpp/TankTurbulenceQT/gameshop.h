#ifndef GAMESHOP_H
#define GAMESHOP_H

#include <QWidget>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QResizeEvent>
#include <QButtonGroup>
#include <QMap>
#include <QVector>
#include <QButtonGroup>

// 道具类型枚举
enum ItemType {
    SKIN_DESERT,
    SKIN_JUNGLE,
    SKIN_SNOW,
    POWERUP_DOUBLE_SCORE,
    POWERUP_SHIELD,
    POWERUP_SPEED_BOOST
};

class GameShop : public QWidget
{
    Q_OBJECT

public:
    struct PlayerData {
        int balance;
        QMap<ItemType, QMap<QString, bool>> purchasedItems; // 按类型存储已购买物品
        QString currentSkin; // 当前使用的皮肤
    };

    QString generateItemDescription(ItemType type);

    PlayerData player1Data = {1000, QMap<ItemType, QMap<QString, bool>>(), ""};
    PlayerData player2Data = {1000, QMap<ItemType, QMap<QString, bool>>(), ""};
    explicit GameShop(QWidget *parent = nullptr);
    void resetItemStates(); // 重置道具购买状态（皮肤保持不变）
    void setPlayerBalances(int player1Balance, int player2Balance); // 设置玩家余额
    void updateBalanceFromScore(int player1Coins, int player2Coins); // 从积分更新余额
    void resetShopAfterGame(int player1Score, int player2Score); // 游戏结束后重置商店

signals:
    void backToMainMenu();  // 返回主菜单信号
    void itemUsed(int playerId, ItemType type, const QString& itemName); // 物品使用信号
    void playerDataUpdated(int playerID,PlayerData data);
    //void itemPurchased(int playerID, ItemType type, const QString& itemName);

protected:
    void showEvent(QShowEvent* event) override;
    void resizeEvent(QResizeEvent *event)override;

public slots:
    void useItem();

private slots:
    void purchaseItem();
    void updateBalanceDisplay();
    void switchPlayer(int playerId); // 切换玩家

private:

    void createItemList();
    void createItemDetails();
    void createBalanceInfo();
    void createButtons();
    void createPurchaseButton();
    void createPlayerSwitch(); // 创建玩家切换控件

    QListWidget *itemList;
    QLabel *itemImage;
    QLabel *itemName;
    QLabel *itemDescription;
    QLabel *itemPrice;
    QLabel *balanceLabel;
    QLabel *currentPlayerLabel; // 显示当前玩家
    QPushButton *purchaseButton;
    QPushButton *backButton;
    QButtonGroup *playerSwitchGroup; // 玩家切换按钮组
    QWidget *playerSwitchContainer;  // 玩家切换控件容器

    // 玩家数据
    void updateItemButtonState(); // 更新物品按钮状态
    ItemType currentSelectedType; // 当前选中的物品类型
    QString currentSelectedItemName; // 当前选中的物品名称
    QMap<ItemType, QString> currentUsedItems; // 记录当前使用的物品
    int currentPlayer = 1; // 当前操作的玩家 (1 或 2)
};

#endif // GAMESHOP_H

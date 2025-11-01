#include "gameshop.h"
#include <QListWidgetItem>
#include <QPixmap>
#include <QMessageBox>
#include <QDebug>
#include <QPalette>
#include <QSpacerItem>
#include <QFontDatabase>
#include <QGridLayout>
#include <QTimer>
#include <QButtonGroup>
#include <QRadioButton>
#include <QVariant>

GameShop::GameShop(QWidget *parent) : QWidget(parent)
{
    // 设置背景
    QPalette pal = palette();
    pal.setBrush(QPalette::Window, QBrush(QPixmap(":/images/shopback").scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation)));
    setAutoFillBackground(true);
    setPalette(pal);

    // 创建主布局（改为网格布局实现精准定位）
    QGridLayout *mainLayout = new QGridLayout(this);
    mainLayout->setHorizontalSpacing(30);
    mainLayout->setVerticalSpacing(20);

    // 在右上角添加玩家切换控件
    createPlayerSwitch();
    mainLayout->addWidget(playerSwitchContainer, 0, 1, Qt::AlignTop | Qt::AlignRight);

    // 确保玩家切换控件在顶层
    playerSwitchContainer->raise();
    // 左侧：物品列表（带偏移）
    QWidget *listContainer = new QWidget;
    QVBoxLayout *listLayout = new QVBoxLayout(listContainer);
    listLayout->setContentsMargins(160, 155, 10, 100);  // 左/上/右/下边距
    listLayout->addStretch(0);  // 顶部弹性空间


    itemList = new QListWidget;
    itemList->setStyleSheet(
        "QListWidget {"
        "   color: black;"
        "   font-size: 27px;"
        "   font-weight: bold;"
        "   font-family: 'Microsoft YaHei', '微软雅黑', sans-serif;"  // 字体类型
        "   background-color: transparent;"
        "   border: none;"
        "}"
        "QListWidget::item {"
        "   padding: 10px;"
        "   background-color: transparent;"
        "}"

        "QListWidget::item:selected {"
        "   background-color: rgba(139, 69, 19, 150);"  // 半透明棕色作为选中背景
        "   color: #FFD700;"  // 选中时字体改为金色
        "}"
        );
    itemList->setFixedWidth(300);
    createItemList();
    listLayout->addWidget(itemList,1);

    mainLayout->addWidget(listContainer, 0, 0);  // 放在第0行第0列

    // 余额显示（正中偏左，顶部偏下）
    createBalanceInfo();
    balanceLabel->setAlignment(Qt::AlignLeft);
    mainLayout->addWidget(balanceLabel, 0, 1, Qt::AlignTop | Qt::AlignLeft);  // 跨列居左

    // 右侧：物品详情
    QWidget *detailContainer = new QWidget;
    QVBoxLayout *detailLayout = new QVBoxLayout(detailContainer);
    detailLayout->setContentsMargins(0, 0, 0, 0);  // 仅保留右侧50px边距（避免贴边）
    detailLayout->setAlignment(Qt::AlignVCenter);  // 水平靠右+垂直居中


    createItemDetails();
    detailLayout->addWidget(itemImage);
    detailLayout->addStretch();  // 添加弹性空间


    createPurchaseButton();
    mainLayout->addWidget(detailContainer, 0, 1, 1, 1);  // 放在第0行第2列
    mainLayout->addWidget(purchaseButton,0,1,Qt::AlignBottom | Qt::AlignRight);

    // 底部：返回按钮
    createButtons();
    mainLayout->addWidget(backButton, 0, 0, Qt::AlignTop | Qt::AlignLeft);

    // 连接信号槽
    connect(itemList, &QListWidget::itemSelectionChanged, this, &GameShop::updateBalanceDisplay);
    connect(purchaseButton, &QPushButton::clicked, this, &GameShop::purchaseItem);
    connect(backButton, &QPushButton::clicked, this, &GameShop::backToMainMenu);
    connect(purchaseButton, &QPushButton::clicked, this, &GameShop::updateItemButtonState); // 新增：更新按钮状态
    connect(itemList, &QListWidget::itemSelectionChanged, this, &GameShop::updateItemButtonState); // 新增：选择变化时更新按钮状态
    connect(purchaseButton, &QPushButton::clicked, this, &GameShop::useItem); // 新增：使用物品连接

}

void GameShop::setPlayerBalances(int player1Balance, int player2Balance)
{
    player1Data.balance = player1Balance;
    player2Data.balance = player2Balance;
    updateBalanceDisplay(); // 更新显示
}

void GameShop::createPlayerSwitch()
{
    // 创建玩家切换按钮组
    playerSwitchGroup = new QButtonGroup(this);

    // 创建整体容器 - 确保在最顶层
    playerSwitchContainer = new QWidget(this);
    playerSwitchContainer->setAttribute(Qt::WA_TransparentForMouseEvents, false); // 确保接收鼠标事件
    playerSwitchContainer->raise(); // 提升到最顶层

    QHBoxLayout *containerLayout = new QHBoxLayout(playerSwitchContainer);
    containerLayout->setContentsMargins(0, 0, 0, 0);
    containerLayout->setSpacing(10);

    // 当前玩家标签
    currentPlayerLabel = new QLabel("玩家1");
    currentPlayerLabel->setStyleSheet(
        "QLabel {"
        "   color: #FFD700;"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "   background-color: rgba(0, 0, 0, 150);"
        "   padding: 5px 10px;"
        "   border-radius: 5px;"
        "}"
        );
    containerLayout->addWidget(currentPlayerLabel);

    // 玩家1按钮 - 使用普通按钮替代单选按钮
    QPushButton *player1Button = new QPushButton("玩家1");
    player1Button->setFixedSize(80, 30);
    player1Button->setCheckable(true);
    player1Button->setStyleSheet(
        "QPushButton {"
        "   color: #FFD700;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "   background-color: rgba(139, 69, 19, 200);"
        "   border-radius: 5px;"
        "}"
        "QPushButton:checked {"
        "   background-color: rgba(160, 82, 45, 255);"
        "   border: 2px solid #FFD700;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(160, 82, 45, 200);"
        "}"
        );
    // 玩家2按钮
    QPushButton *player2Button = new QPushButton("玩家2");
    player2Button->setFixedSize(80, 30);
    player2Button->setCheckable(true);
    player2Button->setStyleSheet(player1Button->styleSheet());

    // 将按钮添加到布局
    containerLayout->addWidget(currentPlayerLabel);
    containerLayout->addWidget(player1Button);
    containerLayout->addWidget(player2Button);

    // 将按钮添加到按钮组并设置ID
    playerSwitchGroup->addButton(player1Button, 1);
    playerSwitchGroup->addButton(player2Button, 2);

    // 默认选择玩家1
    player1Button->setChecked(true);
    currentPlayer = 1;

    // 使用更可靠的信号连接方式
    connect(playerSwitchGroup, QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),
            [=](QAbstractButton* button) {
                int id = playerSwitchGroup->id(button);
                if (id > 0) {
                    switchPlayer(id);
                }
            });
}

void GameShop::switchPlayer(int playerId)
{
    qDebug() << "切换玩家到:" << playerId;
    currentPlayer = playerId;
    currentPlayerLabel->setText(QString("玩家%1").arg(playerId));

    // 更新所有按钮的选中状态
    QAbstractButton* player1Btn = playerSwitchGroup->button(1);
    QAbstractButton* player2Btn = playerSwitchGroup->button(2);

    if (player1Btn) player1Btn->setChecked(playerId == 1);
    if (player2Btn) player2Btn->setChecked(playerId == 2);

    updateBalanceDisplay();

    // 强制刷新界面
    QTimer::singleShot(0, this, [=](){
        if (itemList->currentItem()) {
            QListWidgetItem* current = itemList->currentItem();
            itemList->clearSelection();
            itemList->setCurrentItem(current);
        }
    });
}
void GameShop::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);

    // 确保玩家切换控件在顶层
    if (playerSwitchContainer) {
        playerSwitchContainer->raise();
        playerSwitchContainer->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    }

    // 初始化玩家状态
    switchPlayer(1);
}


void GameShop::createItemList()
{

    // 定义物品信息：名称、类型、价格、图片路径
    QVector<QMap<QString, QVariant>> items = {
        {{"name", "沙漠迷彩皮肤"},
            {"type", QVariant::fromValue(ItemType::SKIN_DESERT)},
            {"price", 100},
            {"image", ":/images/desertSkin"}
        },
        {{"name", "丛林迷彩皮肤"},
            {"type", QVariant::fromValue(ItemType::SKIN_JUNGLE)},
            {"price", 100},
            {"image", ":/images/jungleSkin"}
        },
        {{"name", "雪地迷彩皮肤"},
            {"type", QVariant::fromValue(ItemType::SKIN_SNOW)},
            {"price", 100},
            {"image", ":/images/snowSkin"}
        },
        {{"name", "双倍积分卡"},
            {"type", QVariant::fromValue(ItemType::POWERUP_DOUBLE_SCORE)},
            {"price", 70},
            {"image", ":/images/card"}
        },
        {{"name", "加速引擎"},
            {"type", QVariant::fromValue(ItemType::POWERUP_SPEED_BOOST)},
            {"price", 50},
            {"image", ":/images/accelerator"}
        },
        {{"name", "防护盾"},
         {"type", QVariant::fromValue(ItemType::POWERUP_SHIELD)},
         {"price", 50},
         {"image", ":/images/shield"}}
    };

    for (const auto &item : items) {
        QListWidgetItem *listItem = new QListWidgetItem(item["name"].toString(), itemList);
        listItem->setData(Qt::UserRole, item); // 存储完整物品信息
    }
}

void GameShop::createItemDetails()
{

    // 创建商品展示容器（作为父控件）
    QWidget *imageContainer = new QWidget;
    //imageContainer->setFixedSize(1250, 800);

    // 使用网格布局管理内部元素
    QGridLayout *containerLayout = new QGridLayout(imageContainer);
    //containerLayout->setContentsMargins(700, 0, 0, 0);

    // 创建背景图片的QLabel
    itemImage = new QLabel(imageContainer);
    //itemImage->setFixedSize(1250, 800);
    /*itemImage->setStyleSheet(
        "QLabel {"
        "   background-image: url(:/images/show);"
        "   background-repeat: no-repeat;"
        "   background-position: center;"
        "   background-size: contain;"  // 保持比例完整显示图片
        "   background-color: transparent;"
        "}");*/

    // 修改后仅显示选中物品图片
    itemImage->setStyleSheet("QLabel { background-color: transparent; }");
    // 创建文本标签（现在单独控制位置）

    // 将背景图片放在最底层
    containerLayout->addWidget(itemImage, 0, 0, 1, 1);

    // 创建文本布局（覆盖在图片上方）
    QGridLayout *textLayout = new QGridLayout();
    textLayout->setContentsMargins(0, 0, 0, 0);

    // 添加弹性空间和定位文本
    textLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 0, 0, 1, 3);
    textLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 1, 0);
    textLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 1, 2);
    textLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 2, 0);
    textLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 2, 2);
    textLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 3, 0);

    // 将文本布局添加到容器布局中（覆盖在图片上方）
    containerLayout->addLayout(textLayout, 0, 0, 1, 1);

    QWidget *buttonContainer = new QWidget;
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setContentsMargins(0, 0, 0, 0);


}

void GameShop::createPurchaseButton()
{
    purchaseButton = new QPushButton;
    purchaseButton->setStyleSheet(
        "QPushButton {"
        "   border-image: url(:/images/buy1);"
        "   width: 380px;"
        "   height: 190px;"
        "}"
        "QPushButton:hover {"
        "   border-image: url(:/images/buy2);"
        "}"
        "QPushButton:pressed {"
        "   border-image: url(:/images/buy3);"
        "}"
        "QPushButton:disabled {"
        "   border-image: url(:/images/buy1);"
        "}"
        );
    purchaseButton->setFixedSize(380, 190);
}

void GameShop::createBalanceInfo()
{
    // 使用当前玩家的余额初始化
    int currentBalance = (currentPlayer == 1) ? player1Data.balance : player2Data.balance;
    balanceLabel = new QLabel(QString("%1").arg(currentBalance));
    balanceLabel->setAlignment(Qt::AlignCenter);
    balanceLabel->setStyleSheet(
        "QLabel {"
        "   color: #FFD700;"
        "   font-size: 30px;"
        "   font-weight: bold;"
        "   background-color: rgba(0, 0, 0, 150);"
        "   padding: 10px 20px;"
        "   min-width: 255px;"
        "   min-height: 90px;"
        // 使用背景图片
        "   background-image: url(:/images/change);"
        "   background-repeat: no-repeat;"
        "   background-position: center;"
        "   background-size: 100% 100%;"
        "   background-color: transparent;"
        "   padding-left: 280px;"
        "   padding-top: 60px;"
        // 添加阴影增强可读性
        "   text-shadow: 1px 1px 2px #000;"
        "}"
        );
}
void GameShop::createButtons()
{
    backButton = new QPushButton;

    backButton->setStyleSheet(
        "QPushButton {"
        "   border-image: url(:/images/back1);"  // 正常状态图片
        "   width: 60px;"  // 根据图片实际尺寸调整
        "   height: 60px;"
        "}"
        "QPushButton:hover {"
        "   border-image: url(:/images/back2);"  // 悬停状态
        "}"
        "QPushButton:pressed {"
        "   border-image: url(:/images/back3);"  // 按下状态
        "}"
        "QPushButton:disabled {"
        "   border-image: url(:/images/back1);"  // 禁用状态
        "}"
        );

    backButton->setFixedSize(60, 60);
}

QString GameShop::generateItemDescription(ItemType type)
{
    switch (type) {
    //case Skin: return "更换坦克外观皮肤，在游戏中展示独特造型";
    case SKIN_DESERT:
    case SKIN_JUNGLE:
    case SKIN_SNOW:
        return "更换坦克外观皮肤，在游戏中展示独特造型";
    case POWERUP_DOUBLE_SCORE: return "游戏中击中敌方坦克可获得双倍积分";
    case POWERUP_SPEED_BOOST: return "提高坦克移动速度，获得更快的战场机动性";
    case POWERUP_SHIELD: return "为坦克添加防护盾，可抵御3次子弹攻击";
    default: return "未知物品";
    }
}

void GameShop::updateBalanceDisplay()
{
    QListWidgetItem *selectedItem = itemList->currentItem();
    if (!selectedItem) return;

    QMap<QString, QVariant> itemData = selectedItem->data(Qt::UserRole).toMap();
    QString itemName = itemData["name"].toString();
    int price = itemData["price"].toInt();
    ItemType itemType = itemData["type"].value<ItemType>();
    QString imagePath = itemData["image"].toString();

    // 获取当前玩家数据
    PlayerData &currentPlayerData = (currentPlayer == 1) ? player1Data : player2Data;
    bool purchased = currentPlayerData.purchasedItems[itemType].value(itemName, false);

    // 更新物品详情
    this->itemImage->setPixmap(QPixmap(imagePath).scaled(1400, 1500, Qt::KeepAspectRatio,Qt::SmoothTransformation));

    // 更新余额显示
    balanceLabel->setText(QString("%1").arg(currentPlayerData.balance));

    updateItemButtonState();

    // 更新购买按钮状态

}


void GameShop::purchaseItem()
{
    QListWidgetItem *selectedItem = itemList->currentItem();
    if (!selectedItem) return;

    QMap<QString, QVariant> itemData = selectedItem->data(Qt::UserRole).toMap();
    QString itemName = itemData["name"].toString();
    int price = itemData["price"].toInt();
    ItemType itemType = itemData["type"].value<ItemType>();

    // 获取当前玩家数据
    PlayerData &currentPlayerData = (currentPlayer == 1) ? player1Data : player2Data;

    // 检查余额

    if (!currentPlayerData.purchasedItems[itemType].value(itemName, false)) {
        if (currentPlayerData.balance < price) {
            QMessageBox::warning(this, "余额不足", "金币不足，无法购买此物品！");
            return;
        }

        // 扣除余额并记录购买
        currentPlayerData.balance -= price;
        currentPlayerData.purchasedItems[itemType][itemName] = true;

        // 更新UI
        updateBalanceDisplay();
        QMessageBox::information(this, "购买成功", QString("玩家 %1 已成功购买 %2！").arg(currentPlayer).arg(itemName));

        // 购买后如果是皮肤，自动设置为可使用状态
        if (itemType >= SKIN_DESERT && itemType <= SKIN_SNOW) {
            currentUsedItems[itemType] = itemName;
            currentPlayerData.currentSkin = itemName;
            emit itemUsed(currentPlayer, itemType, itemName);
            //updateItemButtonState();
        }
    }
    else {
        if (itemType >= SKIN_DESERT && itemType <= SKIN_SNOW) {
            currentUsedItems[itemType] = itemName;
            currentPlayerData.currentSkin = itemName;
            QMessageBox::information(this, "该皮肤已购买", QString("玩家 %1 现已成功装备 %2！").arg(currentPlayer).arg(itemName));
            return;
        }
        else {
            currentUsedItems[itemType] = itemName;
            QMessageBox::information(this, "该商品已购买", QString("玩家 %1 已经购买了 %2 并且已在生效中！").arg(currentPlayer).arg(itemName));
            return;
        }
    }
}

void GameShop::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    // 更新背景
    QPalette pal = palette();
    pal.setBrush(QPalette::Window, QBrush(QPixmap(":/images/shopback").scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation)));
    setPalette(pal);

    // 调整物品图片尺寸
    if (itemImage) {
        itemImage->setPixmap(itemImage->pixmap().scaled(
            itemImage->width(), itemImage->height(),
            Qt::KeepAspectRatio, Qt::SmoothTransformation
            ));
    }
}

// 新增：使用物品函数
void GameShop::useItem()
{
    QListWidgetItem *selectedItem = itemList->currentItem();
    if (!selectedItem) return;

    QMap<QString, QVariant> itemData = selectedItem->data(Qt::UserRole).toMap();
    QString itemName = itemData["name"].toString();
    ItemType itemType = itemData["type"].value<ItemType>();

    // 获取当前玩家数据
    PlayerData &currentPlayerData = (currentPlayer == 1) ? player1Data : player2Data;

    // 检查是否已购买
    if (!currentPlayerData.purchasedItems[itemType].value(itemName, false)) {

        return;
    }

    // 处理皮肤类型
    if (itemType >= SKIN_DESERT && itemType <= SKIN_SNOW) {

        // 切换皮肤：先清除该类型之前使用的皮肤
        currentUsedItems[itemType] = itemName;

        // 发送信号通知游戏界面更新皮肤
        emit itemUsed(currentPlayer, itemType, itemName);
        emit playerDataUpdated(currentPlayer, currentPlayerData); // 新增：发送玩家数据更新信号
        // 更新按钮状态
        updateItemButtonState();
    }
    // 处理道具类型
    else if (itemType >= POWERUP_DOUBLE_SCORE && itemType <= POWERUP_SHIELD) {
        // 激活道具效果

        // 发送信号通知游戏界面应用道具效果
        emit itemUsed(currentPlayer, itemType, itemName);
        emit playerDataUpdated(currentPlayer, currentPlayerData); // 新增：发送玩家数据更新信号
        //emit itemPurchased(currentPlayer, itemType, itemName); // 新增：发送物品购买信号
        // 更新按钮状态
        updateItemButtonState();
    }
}

// 新增：更新物品按钮状态
void GameShop::updateItemButtonState()
{
    QListWidgetItem *selectedItem = itemList->currentItem();
    if (!selectedItem) return;

    QMap<QString, QVariant> itemData = selectedItem->data(Qt::UserRole).toMap();
    QString itemName = itemData["name"].toString();
    int price = itemData["price"].toInt();
    ItemType itemType = itemData["type"].value<ItemType>();

    // 获取当前玩家数据
    PlayerData &currentPlayerData = (currentPlayer == 1) ? player1Data : player2Data;
    bool purchased = currentPlayerData.purchasedItems[itemType].value(itemName, false);
    bool isCurrentUsed = currentUsedItems[itemType] == itemName;
    bool isPowerupUsed = itemType >= POWERUP_DOUBLE_SCORE &&
                         itemType <= POWERUP_SHIELD &&
                         !currentPlayerData.purchasedItems[itemType].value(itemName, false);
}

void GameShop::resetItemStates() {
    // 重置道具购买状态（设为未购买）
    for (auto type : {POWERUP_DOUBLE_SCORE, POWERUP_SHIELD, POWERUP_SPEED_BOOST}) {
        player1Data.purchasedItems[type].clear();
        player2Data.purchasedItems[type].clear();
    }
    updateBalanceDisplay();
}

// 从积分更新余额
void GameShop::updateBalanceFromScore(int player1Coins, int player2Coins)
{
    // 积分转化为金币并添加到余额
    player1Data.balance += player1Coins;
    player2Data.balance += player2Coins;
    updateBalanceDisplay();
}

// 游戏结束后重置商店
void GameShop::resetShopAfterGame(int player1Score, int player2Score)
{
    // 更新余额
    updateBalanceFromScore(player1Score, player2Score);

    // 重置道具状态（皮肤保持不变）
    resetItemStates();
}

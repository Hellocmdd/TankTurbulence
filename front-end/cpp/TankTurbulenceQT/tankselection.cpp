#include "tankselection.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QFont>
#include <QFontDatabase>
#include <QSpacerItem>
#include <QFrame>
#include <QPixmap>
#include <QPainter>
#include <QResizeEvent>

TankSelection::TankSelection(QWidget *parent): QWidget(parent)
{
    // 创建背景标签
    backgroundLabel = new QLabel(this);
    backgroundLabel->setScaledContents(true);

    // 创建半透明遮罩
    overlay = new QFrame(this);
    overlay->setStyleSheet("background-color: rgba(0, 0, 0, 0.7); border-radius: 15px;");

    // 主布局（在遮罩上）
    QVBoxLayout *mainLayout = new QVBoxLayout(overlay);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    // 标题
    QLabel *titleLabel = new QLabel("坦克选择", overlay);
    titleLabel->setStyleSheet("color: #FFD700; font-size: 32px; font-weight: bold;");
    titleLabel->setAlignment(Qt::AlignCenter);

    // === 地图选择部分 ===
    QLabel *mapLabel = new QLabel("选择地图:", overlay);
    mapLabel->setStyleSheet("color: white; font-size: 20px; font-weight: bold;");
    mapLabel->setAlignment(Qt::AlignCenter);

    mapSelector = new QComboBox(overlay);
    mapSelector->setStyleSheet(
        "QComboBox {"
        "   background-color: rgba(50, 50, 50, 0.8);"
        "   color: white;"
        "   font-size: 16px;"
        "   padding: 8px;"
        "   border: 2px solid #7CFC00;"
        "   border-radius: 5px;"
        "}"
        "QComboBox::drop-down {"
        "   border: none;"
        "}"
        "QComboBox QAbstractItemView {"
        "   background-color: #333333;"
        "   color: white;"
        "   selection-background-color: #555555;"
        "}"
        );
    mapSelector->addItem("丛林地图 - 绿色战场", 1);
    mapSelector->addItem("雪地地图 - 白色战场", 2);
    mapSelector->setItemIcon(0, QIcon(":/images/wall"));
    mapSelector->setItemIcon(1, QIcon(":/images/snowwall"));

    // === 玩家1部分 ===
    QLabel *player1Label = new QLabel("玩家1", overlay);
    player1Label->setStyleSheet("color: #FFA500; font-size: 20px; font-weight: bold;");
    player1Label->setAlignment(Qt::AlignCenter);

    // 玩家1坦克选择
    QHBoxLayout *player1TankLayout = new QHBoxLayout();
    QLabel *player1TankLabel = new QLabel("坦克类型:", overlay);
    player1TankLabel->setStyleSheet("color: white; font-size: 18px;");

    player1TankSelector = new QComboBox(overlay);
    player1TankSelector->setStyleSheet(
        "QComboBox {"
        "   background-color: rgba(50, 50, 50, 0.8);"
        "   color: white;"
        "   font-size: 16px;"
        "   padding: 8px;"
        "   border: 2px solid #FFA500;"
        "   border-radius: 5px;"
        "}"
        "QComboBox::drop-down {"
        "   border: none;"
        "}"
        "QComboBox QAbstractItemView {"
        "   background-color: #333333;"
        "   color: white;"
        "   selection-background-color: #555555;"
        "}"
        );
    player1TankSelector->addItem("轻型坦克 - 高机动性，低装甲", 1);
    player1TankSelector->addItem("中型坦克 - 平衡型", 2);
    player1TankSelector->addItem("重型坦克 - 高装甲，低机动性", 3);
    player1TankSelector->setItemIcon(0, QIcon(":/images/light"));
    player1TankSelector->setItemIcon(1, QIcon(":/images/balanced"));
    player1TankSelector->setItemIcon(2, QIcon(":/images/heavy"));

    player1TankLayout->addWidget(player1TankLabel);
    player1TankLayout->addWidget(player1TankSelector);

    // === 玩家2部分 ===
    QLabel *player2Label = new QLabel("玩家2", overlay);
    player2Label->setStyleSheet("color: #00BFFF; font-size: 20px; font-weight: bold;");
    player2Label->setAlignment(Qt::AlignCenter);

    // 玩家2坦克选择
    QHBoxLayout *player2TankLayout = new QHBoxLayout();
    QLabel *player2TankLabel = new QLabel("坦克类型:", overlay);
    player2TankLabel->setStyleSheet("color: white; font-size: 18px;");

    player2TankSelector = new QComboBox(overlay);
    player2TankSelector->setStyleSheet(
        "QComboBox {"
        "   background-color: rgba(50, 50, 50, 0.8);"
        "   color: white;"
        "   font-size: 16px;"
        "   padding: 8px;"
        "   border: 2px solid #00BFFF;"
        "   border-radius: 5px;"
        "}"
        "QComboBox::drop-down {"
        "   border: none;"
        "}"
        "QComboBox QAbstractItemView {"
        "   background-color: #333333;"
        "   color: white;"
        "   selection-background-color: #555555;"
        "}"
        );
    player2TankSelector->addItem("轻型坦克 - 高机动性，低装甲", 1);
    player2TankSelector->addItem("中型坦克 - 平衡型", 2);
    player2TankSelector->addItem("重型坦克 - 高装甲，低机动性", 3);
    player2TankSelector->setItemIcon(0, QIcon(":/images/light"));
    player2TankSelector->setItemIcon(1, QIcon(":/images/balanced"));
    player2TankSelector->setItemIcon(2, QIcon(":/images/heavy"));
    player2TankLayout->addWidget(player2TankLabel);
    player2TankLayout->addWidget(player2TankSelector);

    // 按钮部分
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    // 返回按钮
    backButton = new QPushButton("返回", overlay);
    backButton->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(100, 0, 0, 0.8);"
        "   color: white;"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "   padding: 10px 25px;"
        "   border: 2px solid #FF4500;"
        "   border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(150, 0, 0, 0.9);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(70, 0, 0, 0.9);"
        "}"
        );
    backButton->setCursor(Qt::PointingHandCursor);

    // 确认按钮
    confirmButton = new QPushButton("开始战斗", overlay);
    confirmButton->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(0, 100, 0, 0.8);"
        "   color: white;"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "   padding: 10px 25px;"
        "   border: 2px solid #32CD32;"
        "   border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(0, 150, 0, 0.9);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(0, 70, 0, 0.9);"
        "}"
        );
    confirmButton->setCursor(Qt::PointingHandCursor);

    buttonLayout->addWidget(backButton);
    buttonLayout->addSpacing(20);
    buttonLayout->addWidget(confirmButton);

    // 添加部件到主布局
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(mapLabel);
    mainLayout->addWidget(mapSelector);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(player1Label);
    mainLayout->addLayout(player1TankLayout);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(player2Label);
    mainLayout->addLayout(player2TankLayout);
    mainLayout->addStretch(1);
    mainLayout->addLayout(buttonLayout);

    // 连接信号
    connect(backButton, &QPushButton::clicked, this, &TankSelection::backToMainMenu);
    connect(confirmButton, &QPushButton::clicked, this, [this](){
        emit startPreparation();
    });

    // 设置默认选择
    resetSelection();
}

int TankSelection::getPlayer1TankType()
{
    return player1TankSelector->currentData().toInt();
}

int TankSelection::getPlayer2TankType()
{
    return player2TankSelector->currentData().toInt();
}

int TankSelection::getSelectedMapType()
{
    return mapSelector->currentData().toInt();
}

void TankSelection::resizeEvent(QResizeEvent *event)
{
    // 调整背景标签大小以填充整个窗口
    backgroundLabel->setGeometry(0, 0, width(), height());

    // 设置背景图片
    QPixmap bgPixmap(":/images/tankselectback");
    if (!bgPixmap.isNull()) {
        // 缩放图片以适应窗口大小
        bgPixmap = bgPixmap.scaled(width(), height(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        backgroundLabel->setPixmap(bgPixmap);
    }

    // 计算遮罩层大小和位置（居中）
    int overlayWidth = qMin(width() - 100, 600);
    int overlayHeight = qMin(height() - 100, 500); // 高度增加以适应地图选择

    // 设置遮罩层位置居中
    int overlayX = (width() - overlayWidth) / 2;
    int overlayY = (height() - overlayHeight) / 2;

    overlay->setGeometry(overlayX, overlayY, overlayWidth, overlayHeight);

    QWidget::resizeEvent(event);
}

void TankSelection::resetSelection()
{
    mapSelector->setCurrentIndex(0);
    player1TankSelector->setCurrentIndex(0);
    player2TankSelector->setCurrentIndex(0);
}

void TankSelection::initTankSelector(QComboBox* selector, const GameShop::PlayerData& playerData)
{
    selector->clear();
    selector->addItem("轻型坦克 - 高机动性，低装甲", 1);
    selector->addItem("中型坦克 - 平衡型", 2);
    selector->addItem("重型坦克 - 高装甲，低机动性", 3);
}

void TankSelection::applySkinToTankSelector(QComboBox* selector, const QString& skinName)
{
    QIcon skinIcon;
    if (skinName == "沙漠迷彩皮肤") {
        skinIcon = QIcon(":/images/desert");
    } else if (skinName == "丛林迷彩皮肤") {
        skinIcon = QIcon(":/images/jungle");
    } else if (skinName == "雪地迷彩皮肤") {
        skinIcon = QIcon(":/images/snow");
    } else {
        // 使用默认图标
        for (int i = 0; i < selector->count(); i++) {
            int tankType = selector->itemData(i).toInt();
            switch (tankType) {
            case 1: selector->setItemIcon(i, QIcon(":/images/light")); break;
            case 2: selector->setItemIcon(i, QIcon(":/images/balanced")); break;
            case 3: selector->setItemIcon(i, QIcon(":/images/heavy")); break;
            default: break;
            }
        }
        return;
    }

    // 为所有坦克类型设置相同的皮肤图标
    for (int i = 0; i < selector->count(); i++) {
        selector->setItemIcon(i, skinIcon);
    }
}

void TankSelection::setPlayerData(const GameShop::PlayerData& player1Data, const GameShop::PlayerData& player2Data)
{
    this->player1Data = player1Data;
    this->player2Data = player2Data;
    updateUI();
}

void TankSelection::updateUI()
{
    initTankSelector(player1TankSelector, player1Data);
    initTankSelector(player2TankSelector, player2Data);
    // 应用当前皮肤
    applySkinToTankSelector(player1TankSelector, player1Data.currentSkin);
    applySkinToTankSelector(player2TankSelector, player2Data.currentSkin);
}


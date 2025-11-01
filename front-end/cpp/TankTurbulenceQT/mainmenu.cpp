#include "mainmenu.h"
#include <QApplication>
#include <QFont>
#include <QPalette>
#include <QResizeEvent>
#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QTimer>
#include <QHBoxLayout>
#include <QSpacerItem>
#include <iostream>
MainMenu::MainMenu(QWidget *parent) : QWidget(parent)
{
    backgroundImage = QPixmap(":/images/gamemenuback");
    setupUI();
    applyStyle();
}

void MainMenu::setupUI()
{
    // 创建垂直布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    if(!titleLabel) std::cout << "mainLayout is NULL\n";
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(320);

    // 创建返回按钮（直接添加到窗口，不放入任何布局）
    backBtn = new QPushButton(this);
    backBtn->setObjectName("backBtn");  // 方便样式表定位
    backBtn->setCursor(Qt::PointingHandCursor); // 鼠标悬停手势

    // 初始位置和大小（会在resizeEvent中动态调整）
    backBtn->move(20, 20);//width() - 100, 20);
    backBtn->setFixedSize(60, 60);

    // 确保按钮在最顶层
    backBtn->raise();

    // 添加上方空白区域（使按钮垂直居中）
    mainLayout->addStretch(1);

    // 创建按钮容器（确保按钮组居中）
    QWidget *buttonsContainer = new QWidget(this);
    QVBoxLayout *buttonsLayout = new QVBoxLayout(buttonsContainer);
    buttonsLayout->setSpacing(20);
    buttonsLayout->setContentsMargins(0, 0, 0, 30);



    // 创建标题
    titleLabel = new QLabel("", buttonsContainer);
    if(!titleLabel) std::cout << "titleLabel is NULL\n";
    titleLabel->setAlignment(Qt::AlignCenter);

    // 创建按钮
    startBtn = new QPushButton(this);
    if(!startBtn) std::cout << "startBtn is NULL\n";
    shopBtn = new QPushButton(this);
    if(!shopBtn) std::cout << "shopBtn is NULL\n";
    leaderboardBtn = new QPushButton(this);
    if(!leaderboardBtn) std::cout << "leaderboardBtn is NULL\n";

    // 设置按钮大小策略
    startBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    shopBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    leaderboardBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    mainLayout->addWidget(titleLabel);
    buttonsLayout->addSpacing(80); // 标题与按钮间距
    buttonsLayout->addWidget(startBtn);
    buttonsLayout->addSpacing(1); // 按钮间垂直间距
    buttonsLayout->addWidget(shopBtn);
    buttonsLayout->addSpacing(1);
    buttonsLayout->addWidget(leaderboardBtn);

    // 添加按钮容器到主布局
    mainLayout->addWidget(buttonsContainer, 0, Qt::AlignCenter);

    // 添加下方空白区域
    mainLayout->addStretch();

    // 连接信号槽
    connect(backBtn, &QPushButton::clicked, this, &MainMenu::backToPattern);
    connect(startBtn, &QPushButton::clicked, this, &MainMenu::startGame);
    connect(shopBtn, &QPushButton::clicked, this, &MainMenu::openShop);
    connect(leaderboardBtn, &QPushButton::clicked, this, &MainMenu::openLeaderboard);
}

void MainMenu::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    // 重新设置背景图片
    updateBackground();
    updateButtonSizes();

}

void MainMenu::updateBackground()
{
    if (!backgroundImage.isNull()) {
        // 创建适合当前窗口大小的背景图片
        QPixmap scaledBg = backgroundImage.scaled(
            size(),
            Qt::IgnoreAspectRatio,  // 保持宽高比扩展
            Qt::SmoothTransformation
            );

        QPalette pal = palette();
        pal.setBrush(QPalette::Window, scaledBg);
        setAutoFillBackground(true);
        setPalette(pal);
    }
}

void MainMenu::updateButtonSizes()
{

    // 设置按钮最大尺寸（随窗口变化）
    int btnWidth = width() * 0.6;
    int btnHeight = height() * 0.18;
    // 只处理返回按钮大小
    int backBtnSize = qMin(width(), height()) / 12;
    backBtn->setFixedSize(backBtnSize, backBtnSize);
    startBtn->setMinimumSize(btnWidth, btnHeight);
    shopBtn->setMinimumSize(btnWidth, btnHeight);
    leaderboardBtn->setMinimumSize(btnWidth, btnHeight);

    startBtn->setMaximumSize(btnWidth * 1.5, btnHeight * 1.5);
    shopBtn->setMaximumSize(btnWidth * 1.5, btnHeight * 1.5);
    leaderboardBtn->setMaximumSize(btnWidth * 1.5, btnHeight * 1.5);


    // 更新字体大小
    int fontSize = qMin(width(), height()) / 35;
    QFont btnFont = font();
    btnFont.setPointSize(fontSize);
    startBtn->setFont(btnFont);
    shopBtn->setFont(btnFont);
    leaderboardBtn->setFont(btnFont);

    // 更新标题字体
    fontSize = qMin(width(), height()) / 20;
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(fontSize);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
}

void MainMenu::applyStyle()
{
    // 设置透明背景让按钮融入背景
    setStyleSheet("background: transparent;");

    // 标题样式
    titleLabel->setStyleSheet(
        "QLabel {"
        "   color: #FFD700;"
        "   font-weight: bold;"
        "   text-shadow: 2px 2px 4px #000;"
        "}"
        );

    // 通用按钮样式
    QString baseButtonStyle =
        "QPushButton {"
        "   border: none;"
        "   background-repeat: no-repeat;"
        "   background-position: center;"
        "   background-origin: content;"
        "   background-color: transparent;"
        "   color: white;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   transform: scale(1.05);"
        "}"
        "QPushButton:pressed {"
        "   transform: scale(0.95);"
        "}";

    // 应用样式
    startBtn->setStyleSheet(baseButtonStyle +
                            "QPushButton { background-image: url(:/images/begin1); }"
                            "QPushButton:hover { background-image: url(:/images/begin2); }"
                            "QPushButton:pressed { background-image: url(:/images/begin3); }");

    shopBtn->setStyleSheet(baseButtonStyle +
                           "QPushButton { background-image: url(:/images/shop1); }"
                           "QPushButton:hover { background-image: url(:/images/shop2); }"
                           "QPushButton:pressed { background-image: url(:/images/shop3); }");

    leaderboardBtn->setStyleSheet(baseButtonStyle +
                                  "QPushButton { background-image: url(:/images/rank1); }"
                                  "QPushButton:hover { background-image: url(:/images/rank2); }"
                                  "QPushButton:pressed { background-image: url(:/images/rank3); }");
    backBtn->setStyleSheet(
        "QPushButton {"
        "   border: none;"
        "   background-image: url(:/images/back1);"  // 默认状态图片
        "   background-repeat: no-repeat;"
        "   background-position: center;"
        "   background-color: transparent;"
        "}"
        "QPushButton:hover {"
        "   background-image: url(:/images/back2);"  // 悬停状态图片
        "   transform: scale(1.1);"
        "}"
        "QPushButton:pressed {"
        "   background-image: url(:/images/back3);"  // 按下状态图片
        "   transform: scale(0.95);"
        "}"
        );
}

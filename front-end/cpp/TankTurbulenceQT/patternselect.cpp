#include "patternselect.h"
#include <QApplication>
#include <QFont>
#include <QPalette>
#include <QResizeEvent>
#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QTimer>
#include <QHBoxLayout>  // 添加水平布局头文件
#include <QSpacerItem>

Pattern::Pattern(QWidget *parent) : QWidget(parent)
{

    patternBackground = QPixmap(":/images/patternback");
    setupSelectUI();
    applySelectStyle();
}

void Pattern::setupSelectUI()
{
    // 主布局仍然是垂直布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(30);

    // 添加上方空白区域
    mainLayout->addStretch();
    mainLayout->addSpacing(430); // 标题与按钮之间的间距

    // 创建按钮容器（水平布局）
    QWidget *buttonsContainer = new QWidget(this);
    QHBoxLayout *buttonsLayout = new QHBoxLayout(buttonsContainer); // 改为水平布局
    buttonsLayout->setSpacing(0);
    buttonsLayout->setContentsMargins(0, 0, 0, 0);

    // 创建按钮
    singleBtn = new QPushButton(buttonsContainer);
    doubleBtn = new QPushButton(buttonsContainer);

    // 设置按钮大小策略
    singleBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    doubleBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // 添加按钮到水平布局
    //buttonsLayout->addStretch(); // 左侧弹性空间
    buttonsLayout->addWidget(singleBtn);
    buttonsLayout->addSpacing(20); // 按钮间水平间距
    buttonsLayout->addWidget(doubleBtn);
    buttonsLayout->addStretch(); // 右侧弹性空间

    // 添加按钮容器到主布局
    mainLayout->addWidget(buttonsContainer, 0, Qt::AlignCenter);
    mainLayout->addSpacing(40); // 按钮容器与下方空白的间距

    // 添加下方空白区域
    mainLayout->addStretch();

    // 连接信号
    connect(singleBtn, &QPushButton::clicked, this, &Pattern::selectSingle);
    connect(doubleBtn, &QPushButton::clicked, this, &Pattern::selectDouble);
}

void Pattern::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updatebackground();
    updatebuttonSizes();
}

void Pattern::updatebackground()
{
    if (!patternBackground.isNull()) {
        // 使用IgnoreAspectRatio确保完全填充窗口
        QPixmap scaledBg = patternBackground.scaled(
            size(),
            Qt::IgnoreAspectRatio,
            Qt::SmoothTransformation
            );

        QPalette pal = palette();
        pal.setBrush(QPalette::Window, scaledBg);
        setAutoFillBackground(true);
        setPalette(pal);
    }
}

void Pattern::updatebuttonSizes()
{
    // 基于窗口尺寸计算相对大小
    int baseSize = qMin(width(), height()) / 20;

    // 按钮尺寸（保持宽高比）
    int btnWidth = baseSize * 6;
    int btnHeight = baseSize * 6;


    // 设置按钮固定尺寸（保持宽高比）
    singleBtn->setFixedSize(btnWidth, btnHeight);
    doubleBtn->setFixedSize(btnWidth, btnHeight);

    updatebuttonStyle();
}

void Pattern::updatebuttonStyle()
{
    // 获取按钮当前尺寸
    int btnWidth = singleBtn->width();
    int btnHeight = singleBtn->height();

    // 动态生成基础样式
    QString baseButtonStyle = QString(
                                  "QPushButton {"
                                  "   border: none;"
                                  "   background-repeat: no-repeat;"
                                  "   background-position: center;"
                                  "   background-origin: content;"
                                  "   background-color: transparent;"
                                  "   color: white;"
                                  "   font-weight: bold;"
                                  "   background-size: %1px %2px;" // 使用按钮的实际尺寸
                                  "   min-width: %1px;"
                                  "   min-height: %2px;"
                                  "   max-width: %1px;"
                                  "   max-height: %2px;"
                                  "}"
                                  "QPushButton:hover {"
                                  "   transform: scale(1.05);"
                                  "}"
                                  "QPushButton:pressed {"
                                  "   transform: scale(0.95);"
                                  "}"
                                  ).arg(btnWidth).arg(btnHeight);

    // 应用样式到单个按钮
    singleBtn->setStyleSheet(baseButtonStyle +
                             "QPushButton {"
                             "   background-image: url(:/images/danren1);"
                             "}"
                             "QPushButton:hover {"
                             "   background-image: url(:/images/danren2);"
                             "}"
                             "QPushButton:pressed {"
                             "   background-image: url(:/images/danren3);"
                             "}");

    // 应用样式到双人按钮
    doubleBtn->setStyleSheet(baseButtonStyle +
                             "QPushButton {"
                             "   background-image: url(:/images/shuangren1);"
                             "}"
                             "QPushButton:hover {"
                             "   background-image: url(:/images/shuangren2);"
                             "}"
                             "QPushButton:pressed {"
                             "   background-image: url(:/images/shuangren3);"
                             "}");
}

void Pattern::applySelectStyle()
{

    // 设置透明背景让按钮融入背景
    setStyleSheet("background: transparent;");

    // 初始化按钮样式
    updatebuttonStyle();
}

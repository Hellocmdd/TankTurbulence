#include "doubleIDinput.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QFont>
#include <QSpacerItem>
#include <QFrame>
#include <QPixmap>
#include <QPainter>
#include <QResizeEvent>
#include <QDebug>

DoubleIDInput::DoubleIDInput(QWidget *parent): QWidget(parent)
{
    // 创建背景标签
    backgroundLabel = new QLabel(this);
    backgroundLabel->setScaledContents(true);
    backgroundLabel->setGeometry(0, 0, width(), height());

    // 创建文本框区域的背景图片标签
    inputBackgroundLabel = new QLabel(this);
    inputBackgroundLabel->setAlignment(Qt::AlignCenter);

    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setContentsMargins(20, 100, 0, 20);

    // 添加顶部空白区域（使内容下移）
    mainLayout->addStretch(3); // 顶部弹性空间，使内容下移

    // 创建文本框容器
    inputContainer = new QWidget(this); // 保存容器指针，避免使用findChild
    QVBoxLayout *inputLayout = new QVBoxLayout(inputContainer);
    inputLayout->setContentsMargins(110, 240, 0, 0);
    inputLayout->setSpacing(100); // 两个文本框之间的间距

    // 创建水平布局用于向右偏移文本框
    /*QHBoxLayout *hLayout1 = new QHBoxLayout();
    hLayout1->addStretch(1); // 左侧弹性空间
    player1Input = new QLineEdit(inputContainer);
    player1Input->setStyleSheet(
        "QLineEdit {"
        "   background-color: rgba(255, 255, 255, 0.5);"
        "   color: #333333;"
        "   font-size: 18px;"
        "   padding: 8px;"
        "   border: 2px solid #FFA500;"
        "   border-radius: 10px;"
        "}"
        );
    player1Input->setPlaceholderText("玩家1用户名");
    player1Input->setAlignment(Qt::AlignCenter);
    hLayout1->addWidget(player1Input);
    hLayout1->addStretch(0); // 右侧少量空间

    // 创建第二个水平布局
    QHBoxLayout *hLayout2 = new QHBoxLayout();
    hLayout2->addStretch(1); // 左侧弹性空间
    player2Input = new QLineEdit(inputContainer);
    player2Input->setStyleSheet(
        "QLineEdit {"
        "   background-color: rgba(255, 255, 255, 0.5);"
        "   color: #333333;"
        "   font-size: 18px;"
        "   padding: 8px;"
        "   border: 2px solid #00BFFF;"
        "   border-radius: 10px;"
        "}"
        );
    player2Input->setPlaceholderText("玩家2用户名");
    player2Input->setAlignment(Qt::AlignCenter);
    hLayout2->addWidget(player2Input);
    hLayout2->addStretch(0); // 右侧少量空间

    // 将水平布局添加到垂直布局
    inputLayout->addLayout(hLayout1);
    inputLayout->addLayout(hLayout2);*/

    // 直接创建玩家1文本框（父对象为inputContainer，不使用布局）
    player1Input = new QLineEdit(inputContainer);
    player1Input->setStyleSheet(
        "QLineEdit {"
        "   background-color: rgba(255, 255, 255, 0.5);"
        "   color: #333333;"
        "   font-size: 18px;"
        "   padding: 8px;"
        "   border: 2px solid #FFA500;"
        "   border-radius: 10px;"
        "}"
        );
    player1Input->setPlaceholderText("玩家1用户名");
    player1Input->setAlignment(Qt::AlignCenter);
    inputLayout->addWidget(player1Input, 0, Qt::AlignRight); // 右对齐，为后续右移做基础

    // 创建第二个容器：包含玩家2文本框和下一步按钮
    QWidget *player2AndButtonContainer = new QWidget(inputContainer);
    QVBoxLayout *player2ButtonLayout = new QVBoxLayout(player2AndButtonContainer);
    player2ButtonLayout->setContentsMargins(10, 0, 0, 0);
    player2ButtonLayout->setSpacing(24); // 按钮与第二个文本框的间距（保持30px）

    // 玩家2文本框
    player2Input = new QLineEdit(player2AndButtonContainer);
    // 直接创建玩家2文本框（父对象为inputContainer，不使用布局）
    //player2Input = new QLineEdit(inputContainer);
    player2Input->setStyleSheet(
        "QLineEdit {"
        "   background-color: rgba(255, 255, 255, 0.5);"
        "   color: #333333;"
        "   font-size: 18px;"
        "   padding: 8px;"
        "   border: 2px solid #00BFFF;"
        "   border-radius: 10px;"
        "}"
        );
    player2Input->setPlaceholderText("玩家2用户名");
    player2Input->setAlignment(Qt::AlignCenter);
    player2ButtonLayout->addWidget(player2Input, 0, Qt::AlignRight); // 右对齐，为后续右移做基础

    // 创建下一步按钮的容器（放在玩家2输入框下方）
    /*QWidget *buttonContainer = new QWidget(this);
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setContentsMargins(0, 0, 0, 0);

    // 添加弹性空间使按钮靠右
    buttonLayout->addStretch();*/

    // 下一步按钮
    nextButton = new QPushButton(inputContainer);
    nextButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    player2ButtonLayout->addWidget(nextButton, 0, Qt::AlignRight); // 与文本框右对齐
    //buttonLayout->addWidget(nextButton);

    // 将按钮容器添加到文本框容器
    //inputLayout->addSpacing(30); // 文本框和按钮之间的间距
    //inputLayout->addWidget(buttonContainer, 0, Qt::AlignRight);

    inputLayout->addWidget(player2AndButtonContainer, 0, Qt::AlignRight);
    // 将文本框容器添加到主布局
    mainLayout->addWidget(inputContainer, 0, Qt::AlignCenter);

    // 添加下方空白区域
    mainLayout->addStretch(3); // 底部弹性空间

    // 返回按钮（不放在布局中，使用绝对定位）
    backButton = new QPushButton(this);
    backButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    // 连接信号
    connect(nextButton, &QPushButton::clicked, this, [this](){
        if(player1Input->text().isEmpty() || player2Input->text().isEmpty()) {
            QMessageBox::warning(this, "错误", "请输入两个玩家的用户名");
            return;
        }
        emit nextStep();
    });

    connect(backButton, &QPushButton::clicked, this, &DoubleIDInput::backToPattern);

}

QString DoubleIDInput::getPlayer1Username() const
{
    return player1Input->text();
}

QString DoubleIDInput::getPlayer2Username() const
{
    return player2Input->text();
}

void DoubleIDInput::resizeEvent(QResizeEvent *event)
{
    // 调整背景标签大小
    backgroundLabel->setGeometry(0, 0, width(), height());

    // 设置背景图片
    QPixmap bgPixmap(":/images/inputback");
    if (!bgPixmap.isNull()) {
        // 使用KeepAspectRatio保持比例，避免裁剪
        bgPixmap = bgPixmap.scaled(width(), height(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        backgroundLabel->setPixmap(bgPixmap);

        // 居中显示背景图片
        int bgX = (width() - bgPixmap.width()) / 2;
        int bgY = (height() - bgPixmap.height()) / 2;
        backgroundLabel->setGeometry(bgX, bgY, bgPixmap.width(), bgPixmap.height());
    }

    // 设置文本框区域背景图片
    QPixmap inputBgPixmap(":/images/input2");
    if (!inputBgPixmap.isNull()) {
        // 计算文本框容器的大小
        int inputWidth = qMin(width() * 1.0, 900.0);
        int inputHeight = qMin(height() * 1.0, 600.0);

        // 缩放背景图片以适应文本框容器
        inputBgPixmap = inputBgPixmap.scaled(inputWidth, inputHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        inputBackgroundLabel->setPixmap(inputBgPixmap);

        // 居中显示文本框背景，移除上移偏移
        int bgX = (width() - inputWidth) / 2;
        int bgY = (height() - inputHeight) / 2;
        inputBackgroundLabel->setGeometry(bgX, 1.8*bgY, inputWidth, inputHeight);
    }

    // 更新按钮图片大小
    int btnSize = qMin(width(), height()) / 15;
    backButton->setFixedSize(1.2 * btnSize, 1.2 * btnSize);
    nextButton->setFixedSize(3.2 * btnSize, 1.6 * btnSize);

    // 设置返回按钮位置（左上角，稍微偏移）
    int margin = qMax(20, btnSize / 2); // 边距至少20px
    backButton->move(margin, margin);   // 左上角位置，留出边距

    // 设置按钮样式
    QString buttonStyle = QString(
                              "QPushButton {"
                              "   border: none;"
                              "   background-repeat: no-repeat;"
                              "   background-position: center;"
                              "   background-origin: content;"
                              "   background-color: transparent;"
                              "   background-size: %1px %1px;"
                              "}"
                              "QPushButton:hover {"
                              "   transform: scale(1.1);"
                              "}"
                              "QPushButton:pressed {"
                              "   transform: scale(0.95);"
                              "}"
                              ).arg(btnSize);

    backButton->setStyleSheet(buttonStyle +
                              "QPushButton { background-image: url(:/images/back1); }"
                              "QPushButton:hover { background-image: url(:/images/back2); }"
                              "QPushButton:pressed { background-image: url(:/images/back3); }");

    nextButton->setStyleSheet(buttonStyle +
                              "QPushButton { background-image: url(:/images/next); }"
                              "QPushButton:hover { background-image: url(:/images/next1); }"
                              "QPushButton:pressed { background-image: url:/images/next2); }");

    // 设置输入框大小
    int inputWidth = qMin(width() * 0.4, 250.0); // 更窄的输入框
    player1Input->setFixedWidth(inputWidth);
    player2Input->setFixedWidth(inputWidth);

    // 调整文本框位置（减少右移量）
    if (inputContainer) {
        // 1. 固定容器大小（确保有足够空间容纳所有控件）
        /*int containerWidth = width() * 0.6; // 容器宽度为窗口的60%
        int containerHeight = 300; // 足够容纳两个文本框+按钮+间距
        inputContainer->setFixedSize(containerWidth, containerHeight);*/

        // 在居中基础上右移5%窗口宽度，减少偏移量
        int containerX = (width() - inputContainer->width()) / 2 + width() * 0.25 +50;
        int containerY = (height() - inputContainer->height()) / 2.5 + 30; // 垂直居中
        inputContainer->move(containerX, containerY);

        int textBoxOffsetX = 10; // 额外右移10px（可按需调整）
        player1Input->move(player1Input->x() + textBoxOffsetX, player1Input->y());
        player2Input->move(player1Input->x() + textBoxOffsetX, player2Input->y() + 60);

        // 3. 手动微调按钮位置（与文本框保持对齐）
        int btnOffsetX = 15; // 按钮比文本框多右移5px（视觉对齐）
        nextButton->move(nextButton->x() + btnOffsetX, nextButton->y());
    }

    QWidget::resizeEvent(event);
}


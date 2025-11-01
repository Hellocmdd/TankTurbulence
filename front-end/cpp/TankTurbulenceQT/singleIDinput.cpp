#include "singleIDinput.h"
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

SingleIDInput::SingleIDInput(QWidget *parent): QWidget(parent)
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
    mainLayout->setContentsMargins(0, 50, 0, 20);

    // 添加顶部空白区域（使内容下移）
    mainLayout->addStretch(3); // 顶部弹性空间，使内容下移

    // 创建文本框容器
    inputContainer = new QWidget(this); // 保存容器指针，避免使用findChild
    QVBoxLayout *inputLayout = new QVBoxLayout(inputContainer);
    inputLayout->setContentsMargins(130, 0, 0, 0);
    inputLayout->setSpacing(45); // 两个文本框之间的间距

    // 创建水平布局用于向右偏移文本框
    /*QHBoxLayout *hLayout1 = new QHBoxLayout();
    hLayout1->addStretch(2); // 左侧弹性空间
    playerInput = new QLineEdit(inputContainer);
    playerInput->setStyleSheet(
        "QLineEdit {"
        "   background-color: rgba(255, 255, 255, 0.5);"
        "   color: #333333;"
        "   font-size: 18px;"
        "   padding: 8px;"
        "   border: 2px solid #FFA500;"
        "   border-radius: 10px;"
        "}"
        );
    playerInput->setPlaceholderText("玩家1用户名");
    playerInput->setAlignment(Qt::AlignCenter);
    hLayout1->addWidget(playerInput);
    hLayout1->addStretch(0); // 右侧少量空间*/

    // 直接创建文本框，不使用水平布局
    playerInput = new QLineEdit(inputContainer);
    playerInput->setStyleSheet(
        "QLineEdit {"
        "   background-color: rgba(255, 255, 255, 0.5);"
        "   color: #333333;"
        "   font-size: 18px;"
        "   padding: 8px;"
        "   border: 2px solid #FFA500;"
        "   border-radius: 10px;"
        "}"
        );
    playerInput->setPlaceholderText("玩家1用户名");
    playerInput->setAlignment(Qt::AlignCenter);
    inputLayout->addWidget(playerInput, 0, Qt::AlignRight); // 右对齐，为后续右移做基础
    // 将水平布局添加到垂直布局
    //inputLayout->addLayout(hLayout1);
    //inputLayout->addLayout(hLayout2);

    // 创建下一步按钮的容器（放在玩家2输入框下方）
    /*QWidget *buttonContainer = new QWidget(this);
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setContentsMargins(0, 0, 0, 0);

    // 添加弹性空间使按钮靠右
    buttonLayout->addStretch(1);*/

    // 下一步按钮
    nextButton = new QPushButton(inputContainer);//buttonContainer);
    nextButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    inputLayout->addWidget(nextButton, 0, Qt::AlignRight); // 与文本框右对齐
    //buttonLayout->addWidget(nextButton);

    // 将按钮容器添加到文本框容器
    //inputLayout->addSpacing(20); // 文本框和按钮之间的间距
    //inputLayout->addWidget(buttonContainer, 0, Qt::AlignRight);

    // 将文本框容器添加到主布局
    mainLayout->addWidget(inputContainer, 0, Qt::AlignCenter);

    // 添加下方空白区域
    mainLayout->addStretch(1); // 底部弹性空间

    // 返回按钮（不放在布局中，使用绝对定位）
    backButton = new QPushButton(this);
    backButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    // 连接信号
    connect(nextButton, &QPushButton::clicked, this, [this](){
        if(playerInput->text().isEmpty()) {
            QMessageBox::warning(this, "错误", "请输入玩家的用户名");
            return;
        }
        emit nextStep();
    });

    connect(backButton, &QPushButton::clicked, this, &SingleIDInput::backToPattern);
}

QString SingleIDInput::getUsername() const
{
    return playerInput->text();
}

void SingleIDInput::resizeEvent(QResizeEvent *event)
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
    QPixmap inputBgPixmap(":/images/input1");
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
                              "QPushButton:pressed { background-image: url:(/images/next2); }");

    // 设置输入框大小
    int inputWidth = qMin(width() * 0.4, 250.0); // 更窄的输入框
    playerInput->setFixedWidth(inputWidth);
    //player2Input->setFixedWidth(inputWidth);

    // 调整文本框位置（减少右移量）
    if (inputContainer) {
        // 在居中基础上右移5%窗口宽度，减少偏移量
        int containerX = (width() - inputContainer->width()) / 2;// + width() * 0.25 +50;
        int containerY = (height() - inputContainer->height()) / 2.5 + 30; // 垂直居中
        inputContainer->move(containerX, containerY);

        // 手动设置文本框位置（右移）
        int textBoxX = inputContainer->width(); // 放置在容器的60%位置（右侧）
        int textBoxY = 5; // 距离顶部20px
        playerInput->setGeometry(2 * textBoxX, textBoxY, 0, 45);

        // 手动设置按钮位置（在文本框下方，向右偏移）
        int btnX = inputContainer->width(); // 更靠右的位置
        int btnY = textBoxY + 60; // 文本框下方60px
        nextButton->move(btnX, btnY);
    }

    // 直接调整文本框的位置（通过修改水平布局）
    /*QHBoxLayout *hLayout1 = qobject_cast<QHBoxLayout*>(inputContainer->layout()->itemAt(0)->layout());
    if (hLayout1) {
        // 增加左侧弹性空间比例，使文本框右移
        hLayout1->setStretch(0, 5); // 左侧弹性空间设为5
        hLayout1->setStretch(2, 1); // 右侧弹性空间设为1
    }*/

    QWidget::resizeEvent(event);
}

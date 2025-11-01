#include "leaderboard.h"
#include <QHeaderView>
#include <QDebug>
#include <QTableWidgetItem>

Leaderboard::Leaderboard(QWidget *parent) : QWidget(parent)
{
    initUI();

    // 初始化网络管理器
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished, this, &Leaderboard::onNetworkReply);

    // 加载排行榜数据
    loadLeaderboard();
}

void Leaderboard::initUI()
{
    setWindowTitle("游戏排行榜");
    resize(800, 600);

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 创建标题
    QLabel *titleLabel = new QLabel("游戏排行榜", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    mainLayout->addWidget(titleLabel);

    // 创建排行榜表格
    leaderboardTable = new QTableWidget(0, 3, this);
    leaderboardTable->setHorizontalHeaderLabels({"排名", "玩家", "分数"});
    leaderboardTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    leaderboardTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    leaderboardTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    mainLayout->addWidget(leaderboardTable);

    // 创建按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout;

    refreshButton = new QPushButton("刷新", this);
    connect(refreshButton, &QPushButton::clicked, this, &Leaderboard::onRefreshButtonClicked);
    buttonLayout->addWidget(refreshButton);

    backButton = new QPushButton("返回", this);
    connect(backButton, &QPushButton::clicked, this, &Leaderboard::onBackButtonClicked);
    buttonLayout->addWidget(backButton);

    mainLayout->addLayout(buttonLayout);
}

void Leaderboard::loadLeaderboard()
{
    // 发送请求到后端获取排行榜数据
    QNetworkRequest request(QUrl("http://localhost:3000/leaderboard"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    networkManager->get(request);
}

void Leaderboard::onNetworkReply(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray responseData = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(responseData);
        QJsonObject jsonObj = doc.object();

        if (jsonObj.contains("leaderboard") && jsonObj["leaderboard"].isArray()) {
            QJsonArray leaderboardArray = jsonObj["leaderboard"].toArray();

            // 清空表格
            leaderboardTable->setRowCount(0);

            // 填充表格
            for (int i = 0; i < leaderboardArray.size(); i++) {
                QJsonObject playerObj = leaderboardArray[i].toObject();

                leaderboardTable->insertRow(i);

                // 排名
                QTableWidgetItem *rankItem = new QTableWidgetItem(QString::number(i + 1));
                rankItem->setTextAlignment(Qt::AlignCenter);
                leaderboardTable->setItem(i, 0, rankItem);

                // 玩家名
                QTableWidgetItem *nameItem = new QTableWidgetItem(playerObj["userId"].toString());
                nameItem->setTextAlignment(Qt::AlignCenter);
                leaderboardTable->setItem(i, 1, nameItem);

                // 分数（改进后的类型处理）
                QJsonValue scoreValue = playerObj["score"];
                QString scoreStr;
                if (scoreValue.isDouble()) {
                    scoreStr = QString::number(scoreValue.toDouble());
                } else {
                    scoreStr = scoreValue.toString();
                }
                QTableWidgetItem *scoreItem = new QTableWidgetItem(scoreStr);
                scoreItem->setTextAlignment(Qt::AlignCenter);
                leaderboardTable->setItem(i, 2, scoreItem);

                // 为前三名设置特殊样式
                if (i < 3) {
                    QFont font = rankItem->font();
                    font.setBold(true);
                    rankItem->setFont(font);
                    nameItem->setFont(font);
                    scoreItem->setFont(font);

                    if (i == 0) {
                        rankItem->setData(Qt::BackgroundRole, QColor(255, 215, 0));
                        nameItem->setData(Qt::BackgroundRole, QColor(255, 215, 0));
                        scoreItem->setData(Qt::BackgroundRole, QColor(255, 215, 0));
                    } else if (i == 1) {
                        rankItem->setData(Qt::BackgroundRole, QColor(192, 192, 192));
                        nameItem->setData(Qt::BackgroundRole, QColor(192, 192, 192));
                        scoreItem->setData(Qt::BackgroundRole, QColor(192, 192, 192));
                    } else if (i == 2) {
                        rankItem->setData(Qt::BackgroundRole, QColor(205, 127, 50));
                        nameItem->setData(Qt::BackgroundRole, QColor(205, 127, 50));
                        scoreItem->setData(Qt::BackgroundRole, QColor(205, 127, 50));
                    }
                }
            }
        }
    } else {
        qDebug() << "获取排行榜失败:" << reply->errorString();
    }

    reply->deleteLater();
}
void Leaderboard::onBackButtonClicked()
{
    emit backToMainMenu();
}

void Leaderboard::onRefreshButtonClicked()
{
    loadLeaderboard();
}

void Leaderboard::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    // 更新背景
    QPalette pal = palette();
    pal.setBrush(QPalette::Window, QBrush(QPixmap(":/images/rankback").scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation)));
    setPalette(pal);
}

#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QResizeEvent>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

class Leaderboard : public QWidget
{
    Q_OBJECT

public:
    explicit Leaderboard(QWidget *parent = nullptr);

signals:
    void backToMainMenu();  // 返回主菜单信号

private slots:
    void onBackButtonClicked();
    void onRefreshButtonClicked();
    void onNetworkReply(QNetworkReply *reply);

protected:
    void resizeEvent(QResizeEvent *event)override;

private:
    QTableWidget *leaderboardTable;
    QPushButton *backButton;
    QPushButton *refreshButton;
    QNetworkAccessManager *networkManager;

    void initUI();
    void loadLeaderboard();
};

#endif // LEADERBOARD


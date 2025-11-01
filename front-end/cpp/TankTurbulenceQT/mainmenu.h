#ifndef MAINMENU_H
#define MAINMENU_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

class MainMenu : public QWidget
{
    Q_OBJECT

public:
    explicit MainMenu(QWidget *parent = nullptr);

signals:
    void startGame();          // 开始游戏信号
    void openShop();           // 打开商店信号
    void openLeaderboard();    // 打开排行榜信号
    void backToPattern();      // 返回模式选择信号

private:
    // UI 元素
    QLabel *titleLabel;
    QPushButton *startBtn;
    QPushButton *shopBtn;
    QPushButton *leaderboardBtn;
    QPushButton *backBtn;
    QPixmap backgroundImage;

    // 初始化界面
    void setupUI();
    // 设置样式
    void applyStyle();
    //图片自动适应背景
    void resizeEvent(QResizeEvent *event) override;
    void updateBackground();
    void updateButtonSizes();
};

#endif // MAINMENU_H

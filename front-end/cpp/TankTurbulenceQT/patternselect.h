#ifndef PATTERNSELECT_H
#define PATTERNSELECT_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

class Pattern : public QWidget
{
    Q_OBJECT

public:
    explicit Pattern(QWidget *parent = nullptr);

signals:
    void selectSingle();//选择单人模式
    void selectDouble();//选择双人模式

private:
    // UI 元素
    QPushButton *singleBtn;
    QPushButton *doubleBtn;
    QPixmap patternBackground;

    // 初始化界面
    void setupSelectUI();
    // 设置样式
    void applySelectStyle();
    //图片自动适应背景
    void resizeEvent(QResizeEvent *event) override;
    void updatebackground();
    void updatebuttonSizes();
    void updatebuttonStyle();
};

#endif // PATTERNSELECT_H

#ifndef SINGLEIDINPUT_H
#define SINGLEIDINPUT_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>

class SingleIDInput : public QWidget
{
    Q_OBJECT

public:
    explicit SingleIDInput(QWidget *parent = nullptr);
    QString getUsername() const;

signals:
    void nextStep();           // 下一步信号
    void backToPattern();      // 返回模式选择信号
    void usernamesSubmitted(bool success);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:

private:
    QLineEdit *playerInput;
    QLabel *inputBackgroundLabel;
    QWidget *inputContainer;
    QPushButton *nextButton;
    QPushButton *backButton;
    QLabel *backgroundLabel;   // 背景图片标签
    QFrame *overlay;           // 半透明遮罩
    QNetworkAccessManager *networkManager;
};

#endif // SINGLEIDINPUT_H

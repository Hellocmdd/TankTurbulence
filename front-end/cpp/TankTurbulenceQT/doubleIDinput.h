#ifndef DOUBLEIDINPUT_H
#define DOUBLEIDINPUT_H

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

class DoubleIDInput : public QWidget
{
    Q_OBJECT

public:
    explicit DoubleIDInput(QWidget *parent = nullptr);
    QString getPlayer1Username() const;
    QString getPlayer2Username() const;

signals:
    void nextStep();           // 下一步信号
    void backToPattern();      // 返回模式选择信号
    void usernamesSubmitted(bool success);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:

private:
    QLineEdit *player1Input;
    QLineEdit *player2Input;
    QLabel *inputBackgroundLabel;
    QWidget *inputContainer;
    QPushButton *nextButton;
    QPushButton *backButton;
    QLabel *backgroundLabel;   // 背景图片标签
    QFrame *overlay;           // 半透明遮罩
    QNetworkAccessManager *networkManager;
};

#endif // DOUBLEIDINPUT_H


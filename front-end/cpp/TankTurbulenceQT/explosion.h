// explosion.h
#ifndef EXPLOSION_H
#define EXPLOSION_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>

class Explosion : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    // 修改构造函数，接受图片路径列表
    explicit Explosion(QPointF position, const QStringList& framePaths, QObject *parent = nullptr);

signals:
    void finished();

private slots:
    void nextFrame();

private:
    QTimer *animationTimer;
    int currentFrame = 0;
    QVector<QPixmap> frames;
};

#endif // EXPLOSION_H

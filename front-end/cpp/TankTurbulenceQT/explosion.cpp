// explosion.cpp
#include "explosion.h"
#include <QPainter>
#include <QDebug>

Explosion::Explosion(QPointF position, const QStringList& framePaths, QObject *parent)
    : QObject(parent)
{
    // 加载所有指定的图片帧
    for (const QString& path : framePaths) {
        QPixmap frame(path);
        if (!frame.isNull()) {
            frames.append(frame.scaled(60, 60)); // 统一缩放尺寸
        } else {
            qDebug() << "Error: Failed to load frame at" << path;
        }
    }

    // 设置初始图像
    if (!frames.isEmpty()) {
        setPixmap(frames.first());
    } else {
        qDebug() << "Error: No explosion frames loaded!";
    }

    setPos(position.x() - 20, position.y() - 20); // 居中显示
    setZValue(20); // 确保显示在最上层

    // 设置动画定时器
    animationTimer = new QTimer(this);
    connect(animationTimer, &QTimer::timeout, this, &Explosion::nextFrame);
    animationTimer->start(200); // 每200ms更新一帧
}


void Explosion::nextFrame()
{
    currentFrame++;
    if (currentFrame < frames.size()) {
        setPixmap(frames[currentFrame]);
    } else {
        animationTimer->stop();
        emit finished();
        deleteLater();
    }
}

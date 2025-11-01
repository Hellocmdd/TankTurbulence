#include "bullet.h"
#include <QPixmap>
#include <QDebug>
#include <cmath>
#include <QPainter>

Bullet::Bullet(qreal rotation, bool isPlayer1) : direction(rotation), m_isPlayer1(isPlayer1)
{
    // 加载子弹图片
    QPixmap pix(":/images/bullet");
    if (!pix.isNull()) {
        pix = pix.scaled(7, 7);
        setPixmap(pix);
        // 设置子弹的变换原点为中心点
        setTransformOriginPoint(pix.width()/2, pix.height()/2);
    }
    setRotation(rotation);
    setZValue(10); // 确保子弹显示在最上层
    
    // 初始化速度向量
    qreal angle = rotation * M_PI / 180.0;
    velocity = QPointF(speed * qSin(angle), -speed * qCos(angle));
}

qreal Bullet::getRadius()
{
    QRectF rect = boundingRect();
    return qMax(rect.width(), rect.height()) / 2.0;
}
QPainterPath Bullet::shape()
{
    // 创建精确的碰撞形状（圆形）
    QPainterPath path;
    path.addEllipse(boundingRect());
    return path;
}

Bullet::~Bullet() {
    //qDebug() << "Bullet deleted";
}

void Bullet::move()
{
    // 检查子弹是否应该被销毁
    if (shouldBeDestroyed()) {
        // 添加淡出效果
        if (bounceCount >= maxBounce - 2) {
            setOpacity(0.5); // 最后两次反弹时开始淡出
        }
        return; // 停止移动
    }
    
    // 使用速度向量进行移动，更精确的物理模拟
    setPos(x() + velocity.x(), y() + velocity.y());
    
    // 更新旋转角度以匹配速度方向
    qreal angle = qAtan2(velocity.x(), -velocity.y()) * 180.0 / M_PI;
    setRotation(angle);
}

void Bullet::bounce()
{
    if (bounceCount < maxBounce) {
        bounceCount++;
    }
}

void Bullet::setVelocity(qreal vx, qreal vy)
{
    velocity = QPointF(vx, vy);
}

QPointF Bullet::getVelocity() const
{
    return velocity;
}

void Bullet::applyBounce(const QPointF& normal)
{
    // 计算反弹后的速度向量
    // 使用反射公式: v' = v - 2(v·n)n
    qreal dotProduct = velocity.x() * normal.x() + velocity.y() * normal.y();
    QPointF reflectedVelocity = velocity - 2 * dotProduct * normal;
    
    // 应用能量损失
    reflectedVelocity *= bounceEnergy;
    
    // 检查速度是否足够大，如果太小则停止反弹
    qreal speed = qSqrt(reflectedVelocity.x() * reflectedVelocity.x() + 
                        reflectedVelocity.y() * reflectedVelocity.y());
    
    if (speed >= minBounceSpeed) {
        velocity = reflectedVelocity;
        bounce();
    } else {
        // 速度太小，子弹消失
        velocity = QPointF(0, 0);
    }
}

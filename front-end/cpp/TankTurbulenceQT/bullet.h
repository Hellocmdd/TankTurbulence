#ifndef BULLET_H
#define BULLET_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QGraphicsItem>
#include <QPointF>

class Bullet : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit Bullet(qreal rotation, bool isPlayer1); // 修改构造函数
    ~Bullet();
    qreal getRadius();
    void move(); // 移动子弹
    int getDamage() { return damage; }
    void bounce();
    bool canBounce() {return bounceCount < maxBounce;}
    QPainterPath shape();
    bool isPlayer1() const { return m_isPlayer1; } // 添加访问函数
    
    // 新增反弹相关方法
    void setVelocity(qreal vx, qreal vy);
    QPointF getVelocity() const;
    void applyBounce(const QPointF& normal);
    void setBounceEnergy(qreal energy) { bounceEnergy = energy; }
    qreal getBounceEnergy() const { return bounceEnergy; }
    bool shouldBeDestroyed() const { return velocity.isNull() || bounceCount >= maxBounce; }


private:
    bool m_isPlayer1; // 添加玩家标记
    int speed = 3; // 子弹速度
    int damage = 25; // 子弹伤害值
    qreal direction; // 移动方向（角度）
    int bounceCount = 0;
    const int maxBounce = 10;
    
    // 新增反弹相关属性
    QPointF velocity; // 子弹速度向量
    qreal bounceEnergy = 0.8; // 反弹能量损失系数 (0-1)
    qreal minBounceSpeed = 1.0; // 最小反弹速度

};

#endif // BULLET_H

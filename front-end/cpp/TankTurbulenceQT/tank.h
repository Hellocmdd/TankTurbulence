#ifndef TANK_H
#define TANK_H

#include "gameshop.h"
#include <QGraphicsPixmapItem>
#include <QObject>
#include <QTimer>

class Tank : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit Tank(int speed = 1,int rotationSpeed = 1, int health =100, bool isAI = false, QObject *parent = nullptr);

    // 坦克控制方法
    void rotateLeft();
    void rotateRight();
    void moveForward();
    void moveBackward();

    int getHealth();
    void takeDamage(int damage);
    void setHealth(int health);
    bool isDestroyed();//检测坦克是否被摧毁
    qreal getGunLength();
    // 碰撞处理
    void handleCollision();

    //获取炮管位置
    QPointF getGunEndpoint();

    bool isAI() {return m_isAI;}

    // 物品效果
    QMap<ItemType, QVariant> activeItems; // 道具及其参数
    void setCurrentSkin(const QString& skinName);
    QString getCurrentSkin() const;
    void activatePowerUp(ItemType type, int durationSeconds = 0);
    void deactivatePowerUp(ItemType type);
    bool isPowerUpActive(ItemType type) const;
    bool hasShield() const;
    void reduceShield();
    void resetShield();

signals:
    void destroyed(QPointF position);
    void powerUpActivated(ItemType type);
    void powerUpDeactivated(ItemType type);

private slots:
    void onPowerUpExpired(ItemType type);

private:
    int speed; // 坦克移动速度
    int rotationSpeed; // 旋转速度
    int health;
    int maxHealth;
    bool destroyedState = false;
    bool m_isAI;
    const int Height = 20;
    const int Width = 20;

    QPixmap updatePixmap();
    QString currentSkin;
    QMap<ItemType, QTimer*> powerUpTimers; // 道具计时器
    qreal originalSpeed;
};

#endif // TANK_H

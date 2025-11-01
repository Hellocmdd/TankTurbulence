#include "wall.h"
#include <QPixmap>
#include <QPainter>
#include <QGraphicsScene>

Wall::Wall(WallType type, MapType mapType) :
    type(type), mapType(mapType)
{
    // 根据墙壁类型和地图类型设置不同的图片
    QString imagePath;

    if (type == Steel) {
        // 钢铁墙
        health = 100000;
        if(mapType == JUNGLE) imagePath = ":/images/wall";
        else if(mapType == SNOW) imagePath = ":/images/snowwall";
        else
            imagePath = ":/images/edge";
        //imagePath = (mapType == JUNGLE) ? ":/images/wall" : ":/images/snowwall";
    } else {
        // 砖墙
        health = 50000;
        if(mapType == JUNGLE) imagePath = ":/images/wall";
        else if(mapType == SNOW) imagePath = ":/images/snowwall";
        else
            imagePath = ":/images/edge";
        //imagePath = (mapType == JUNGLE) ? ":/images/wall" : ":/images/snowwall";
    }

    // 加载并设置图片
    QPixmap pixmap(imagePath);
    if (!pixmap.isNull()) {
        setPixmap(pixmap.scaled(Height, Width));
    } else {
        // 如果图片加载失败，使用默认颜色矩形
        QPixmap defaultPixmap(Height, Width);
        defaultPixmap.fill((type == Steel) ? Qt::darkGray : Qt::red);
        setPixmap(defaultPixmap);
        qDebug() << "Failed to load wall image:" << imagePath;
    }

    // 设置碰撞检测
    setShapeMode(QGraphicsPixmapItem::BoundingRectShape);
}

QPainterPath Wall::shape() const
{
    QPainterPath path;
    path.addRect(boundingRect());
    return path;
}

void Wall::takeDamage(int damage)
{
    health -= damage;
    if (health <= 0) {
        if (scene()) {
            scene()->removeItem(this);
        }
        delete this;
    }
}

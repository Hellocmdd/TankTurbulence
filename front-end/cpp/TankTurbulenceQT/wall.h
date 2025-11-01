#ifndef WALL_H
#define WALL_H

#include <QGraphicsPixmapItem>
#include <QPainterPath>

class Wall : public QGraphicsPixmapItem
{
public:
    // 墙壁类型枚举
    enum WallType { Brick, Steel };

    // 地图类型枚举
    enum MapType { JUNGLE, SNOW, EDGE };

    // 构造函数
    explicit Wall(WallType type = Brick, MapType mapType = EDGE); // 合并构造函数，设置默认参数

    // 获取墙壁属性
    int getHealth() const { return health; }
    WallType getType() const { return type; }
    int height() const { return Height; }
    int width() const { return Width; }
    MapType getMapType() const { return mapType; } // 新增：获取地图类型

    // 墙壁行为
    void takeDamage(int damage);
    QPainterPath shape() const override;

    // 静态常量
    static constexpr int Height = 12;
    static constexpr int Width = 12;

private:
    int health;
    WallType type;
    MapType mapType;
};

#endif // WALL_H

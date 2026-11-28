#ifndef CIRCLE_H
#define CIRCLE_H
#include "Shape.h"
#include <cmath>

class Circle : public Shape {
private:
    double radius; // 半径

public:
    // 构造函数
    Circle(double r) : radius(r) {
        if (r <= 0) {
            throw InvalidShapeException("圆的半径必须大于0");
        }
    }

    // 获取半径
    double getRadius() const { return radius; }

    // 缩放圆形
    void scale(double factor) {
        if (factor <= 0) {
            throw InvalidShapeException("缩放因子必须大于0");
        }
        radius *= factor;
    }

    // 计算面积
    double getArea() const override {
        return M_PI * radius * radius;
    }

    // 计算周长
    double getPerimeter() const override {
        return 2 * M_PI * radius;
    }

    // 显示图形信息
    void display() const override {
        cout << "圆形○ - 半径: " << radius << endl;
        cout << "  面积: " << getArea() << endl;
        cout << "  周长: " << getPerimeter() << endl;
    }

    // 绘制ASCII字符画，返回字符画字符串
    string getAsciiArt() const override {
        return "○";
    }
};

#endif // CIRCLE_H

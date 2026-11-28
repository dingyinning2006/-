#ifndef RECTANGLE_H
#define RECTANGLE_H
#include "Shape.h"
#include <cmath>

class Rectangle : public Shape {
private:
    double width;  // 宽
    double height; // 高
    double rotationAngle; // 旋转角度（度）

public:
    // 构造函数
    Rectangle(double w, double h) : width(w), height(h), rotationAngle(0) {
        if (w <= 0 || h <= 0) {
            throw InvalidShapeException("矩形的宽度和高度必须大于0");
        }
    }

    // 获取宽度
    double getWidth() const { return width; }

    // 获取高度
    double getHeight() const { return height; }

    // 获取旋转角度
    double getRotationAngle() const { return rotationAngle; }

    // 设置旋转角度
    void setRotationAngle(double angle) { rotationAngle = fmod(angle, 360); }

    // 缩放矩形
    void scale(double factor) {
        if (factor <= 0) {
            throw InvalidShapeException("缩放因子必须大于0");
        }
        width *= factor;
        height *= factor;
    }

    // 旋转矩形
    void rotate(double angle) {
        rotationAngle = fmod(rotationAngle + angle, 360);
    }

    // 计算面积
    double getArea() const override {
        return width * height;
    }

    // 计算周长
    double getPerimeter() const override {
        return 2 * (width + height);
    }

    // 显示图形信息
    void display() const override {
        cout << "矩形□ - 宽度: " << width << ", 高度: " << height;
        if (rotationAngle != 0) {
            cout << ", 旋转角度: " << rotationAngle << "°";
        }
        cout << endl;
        cout << "  面积: " << getArea() << endl;
        cout << "  周长: " << getPerimeter() << endl;
    }

    // 绘制ASCII字符画，返回字符画字符串
    string getAsciiArt() const override {
        if (rotationAngle == 0 || rotationAngle == 180) {
            return "□";
        } else if (rotationAngle == 90 || rotationAngle == 270) {
            return "▭";
        } else {
            return "▭"; // 对于其他角度，使用通用矩形表示
        }
    }
};

#endif // RECTANGLE_H

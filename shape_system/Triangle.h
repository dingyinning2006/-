#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "Shape.h"
#include <cmath>

class Triangle : public Shape {
private:
    double side1; // 边1
    double side2; // 边2
    double side3; // 边3
    double rotationAngle; // 旋转角度（度）

    // 检查三角形是否合法
    bool isValid() const {
        return (side1 + side2 > side3) &&
               (side1 + side3 > side2) &&
               (side2 + side3 > side1) &&
               (side1 > 0) && (side2 > 0) && (side3 > 0);
    }

public:
    // 构造函数
    Triangle(double s1, double s2, double s3) : side1(s1), side2(s2), side3(s3), rotationAngle(0) {
        if (!isValid()) {
            throw InvalidShapeException("非法三角形：两边之和必须大于第三边，且所有边长必须大于0");
        }
    }

    // 获取第一条边
    double getSide1() const { return side1; }

    // 获取第二条边
    double getSide2() const { return side2; }

    // 获取第三条边
    double getSide3() const { return side3; }

    // 获取旋转角度
    double getRotationAngle() const { return rotationAngle; }

    // 设置旋转角度
    void setRotationAngle(double angle) { rotationAngle = fmod(angle, 360); }

    // 缩放三角形
    void scale(double factor) {
        if (factor <= 0) {
            throw InvalidShapeException("缩放因子必须大于0");
        }
        side1 *= factor;
        side2 *= factor;
        side3 *= factor;
    }

    // 旋转三角形
    void rotate(double angle) {
        rotationAngle = fmod(rotationAngle + angle, 360);
    }

    // 计算面积（使用海伦公式）
    double getArea() const override {
        double s = getPerimeter() / 2;
        return sqrt(s * (s - side1) * (s - side2) * (s - side3));
    }

    // 计算周长
    double getPerimeter() const override {
        return side1 + side2 + side3;
    }

    // 显示图形信息
    void display() const override {
        cout << "三角形△ - 边长: " << side1 << ", " << side2 << ", " << side3;
        if (rotationAngle != 0) {
            cout << ", 旋转角度: " << rotationAngle << "°";
        }
        cout << endl;
        cout << "  面积: " << getArea() << endl;
        cout << "  周长: " << getPerimeter() << endl;
    }

    // 绘制ASCII字符画，返回字符画字符串
    string getAsciiArt() const override {
        // 根据旋转角度返回不同的三角形表示
        if (rotationAngle == 0 || rotationAngle == 180) {
            return "△";
        } else if (rotationAngle == 90 || rotationAngle == 270) {
            return "▽";
        } else {
            return "△"; // 对于其他角度，使用通用三角形表示
        }
    }
};

#endif // TRIANGLE_H

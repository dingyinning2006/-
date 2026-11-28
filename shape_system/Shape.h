#ifndef SHAPE_H
#define SHAPE_H

#include <iostream>
#include <string>
#include <stdexcept>
#include <sstream>
using namespace std;

// 自定义异常类，用于处理非法图形
class InvalidShapeException : public exception {
private:
    string message;
public:
    InvalidShapeException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// 抽象基类 Shape
class Shape {
public:
    Shape() {}
    virtual ~Shape() {}

    // 纯虚函数，计算面积
    virtual double getArea() const = 0;

    // 纯虚函数，计算周长
    virtual double getPerimeter() const = 0;

    // 虚函数，显示图形信息
    virtual void display() const = 0;

    // 纯虚函数，绘制ASCII字符画，返回字符画字符串
    virtual string getAsciiArt() const = 0;

    // 纯虚函数，绘制ASCII字符画（保持向后兼容）
    virtual void drawAscii() const {
        cout << getAsciiArt() << endl;
    }
};

#endif // SHAPE_H

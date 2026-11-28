#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <limits>
#include "Shape.h"
#include "Circle.h"
#include "Rectangle.h"
#include "Triangle.h"
using namespace std;

// 显示主菜单
void displayMenu() {
    cout << "\n===== 图形绘制与面积周长计算系统 =====" << endl;
    cout << "1. 添加图形" << endl;
    cout << "2. 显示所有图形" << endl;
    cout << "3. 计算所有图形总面积" << endl;
    cout << "4. 计算所有图形总周长" << endl;
    cout << "5. 修改图形" << endl;
    cout << "6. 删除图形" << endl;
    cout << "7. 从文件加载图形" << endl;
    cout << "8. 按类型筛选图形" << endl;
    cout << "9. 按面积区间筛选图形" << endl;
    cout << "0. 退出系统" << endl;
    cout << "=====================================" << endl;
    cout << "请选择操作: ";
}

// 显示添加图形菜单
void displayAddMenu() {
    cout << "\n===== 添加图形 =====" << endl;
    cout << "1. 添加圆形" << endl;
    cout << "2. 添加矩形" << endl;
    cout << "3. 添加三角形" << endl;
    cout << "0. 返回主菜单" << endl;
    cout << "=================" << endl;
    cout << "请选择操作: ";
}

// 添加圆形
void addCircle(vector<unique_ptr<Shape>>& shapes) {
    double radius;
    cout << "请输入圆的半径: ";
    cin >> radius;

    try {
        shapes.push_back(make_unique<Circle>(radius));
        cout << "圆形添加成功！" << endl;
        cout << "○" << endl;

        // 询问是否保存到文件
        char choice;
        cout << "\n是否要将此圆形保存到文件? (y/n): ";
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            string filename;
            cout << "请输入要保存的文件名: ";
            cin >> filename;

            ofstream outFile(filename);
            if (!outFile) {
                cout << "无法创建文件: " << filename << endl;
                return;
            }

            // 写入图形数量
            outFile << "1" << endl;

            // 写入圆形信息
            outFile << "0 " << radius << endl;

            outFile.close();
            cout << "圆形已成功保存到文件: " << filename << endl;
        }
    } catch (const InvalidShapeException& e) {
        cout << "错误: " << e.what() << endl;
    }
}

// 添加矩形
void addRectangle(vector<unique_ptr<Shape>>& shapes) {
    double width, height;
    cout << "请输入矩形的宽度: ";
    cin >> width;
    cout << "请输入矩形的高度: ";
    cin >> height;

    try {
        shapes.push_back(make_unique<Rectangle>(width, height));
        cout << "矩形添加成功！" << endl;
        cout << "□" << endl;

        // 询问是否保存到文件
        char choice;
        cout << "\n是否要将此矩形保存到文件? (y/n): ";
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            string filename;
            cout << "请输入要保存的文件名: ";
            cin >> filename;

            ofstream outFile(filename);
            if (!outFile) {
                cout << "无法创建文件: " << filename << endl;
                return;
            }

            // 写入图形数量
            outFile << "1" << endl;

            // 写入矩形信息
            outFile << "1 " << width << " " << height << endl;

            outFile.close();
            cout << "矩形已成功保存到文件: " << filename << endl;
        }
    } catch (const InvalidShapeException& e) {
        cout << "错误: " << e.what() << endl;
    }
}

// 添加三角形
void addTriangle(vector<unique_ptr<Shape>>& shapes) {
    double side1, side2, side3;
    cout << "请输入三角形的第一条边长: ";
    cin >> side1;
    cout << "请输入三角形的第二条边长: ";
    cin >> side2;
    cout << "请输入三角形的第三条边长: ";
    cin >> side3;

    try {
        shapes.push_back(make_unique<Triangle>(side1, side2, side3));
        cout << "三角形添加成功！" << endl;
        cout << "△" << endl;

        // 询问是否保存到文件
        char choice;
        cout << "\n是否要将此三角形保存到文件? (y/n): ";
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            string filename;
            cout << "请输入要保存的文件名: ";
            cin >> filename;

            ofstream outFile(filename);
            if (!outFile) {
                cout << "无法创建文件: " << filename << endl;
                return;
            }

            // 写入图形数量
            outFile << "1" << endl;

            // 写入三角形信息
            outFile << "2 " << side1 << " " << side2 << " " << side3 << endl;

            outFile.close();
            cout << "三角形已成功保存到文件: " << filename << endl;
        }
    } catch (const InvalidShapeException& e) {
        cout << "错误: " << e.what() << endl;
    }
}

// 显示所有图形
void displayAllShapes(const vector<unique_ptr<Shape>>& shapes) {
    if (shapes.empty()) {
        cout << "当前没有图形。" << endl;
        return;
    }

    cout << "\n===== 所有图形信息 =====" << endl;
    for (size_t i = 0; i < shapes.size(); ++i) {
        cout << "\n图形 #" << (i + 1) << ": ";

        // 根据图形类型直接显示带字符画的信息
        if (dynamic_cast<Circle*>(shapes[i].get())) {
            cout << "圆形○ - 半径: " << dynamic_cast<Circle*>(shapes[i].get())->getRadius() << endl;
            cout << "  面积: " << shapes[i]->getArea() << endl;
            cout << "  周长: " << shapes[i]->getPerimeter() << endl;
        } else if (dynamic_cast<Rectangle*>(shapes[i].get())) {
            cout << "矩形□ - 宽度: " << dynamic_cast<Rectangle*>(shapes[i].get())->getWidth()
                 << ", 高度: " << dynamic_cast<Rectangle*>(shapes[i].get())->getHeight();
            if (dynamic_cast<Rectangle*>(shapes[i].get())->getRotationAngle() != 0) {
                cout << ", 旋转角度: " << dynamic_cast<Rectangle*>(shapes[i].get())->getRotationAngle() << "°";
            }
            cout << endl;
            cout << "  面积: " << shapes[i]->getArea() << endl;
            cout << "  周长: " << shapes[i]->getPerimeter() << endl;
        } else if (dynamic_cast<Triangle*>(shapes[i].get())) {
            cout << "三角形△ - 边长: "
                 << dynamic_cast<Triangle*>(shapes[i].get())->getSide1() << ", "
                 << dynamic_cast<Triangle*>(shapes[i].get())->getSide2() << ", "
                 << dynamic_cast<Triangle*>(shapes[i].get())->getSide3();
            if (dynamic_cast<Triangle*>(shapes[i].get())->getRotationAngle() != 0) {
                cout << ", 旋转角度: " << dynamic_cast<Triangle*>(shapes[i].get())->getRotationAngle() << "°";
            }
            cout << endl;
            cout << "  面积: " << shapes[i]->getArea() << endl;
            cout << "  周长: " << shapes[i]->getPerimeter() << endl;
        }
    }
    cout << "=========================" << endl;
}

// 计算所有图形总面积
void calculateTotalArea(const vector<unique_ptr<Shape>>& shapes) {
    if (shapes.empty()) {
        cout << "当前没有图形。" << endl;
        return;
    }

    double totalArea = 0.0;
    for (const auto& shape : shapes) {
        totalArea += shape->getArea();
    }

    cout << "所有图形的总面积为: " << totalArea << endl;
}

// 计算所有图形总周长
void calculateTotalPerimeter(const vector<unique_ptr<Shape>>& shapes) {
    if (shapes.empty()) {
        cout << "当前没有图形。" << endl;
        return;
    }

    double totalPerimeter = 0.0;
    for (const auto& shape : shapes) {
        totalPerimeter += shape->getPerimeter();
    }

    cout << "所有图形的总周长为: " << totalPerimeter << endl;
}

// 修改图形
void modifyShape(vector<unique_ptr<Shape>>& shapes) {
    if (shapes.empty()) {
        cout << "当前没有图形。" << endl;
        return;
    }

    displayAllShapes(shapes);

    int index;
    cout << "请输入要修改的图形序号: ";
    cin >> index;

    if (index < 1 || index > static_cast<int>(shapes.size())) {
        cout << "无效的图形序号。" << endl;
        return;
    }

    --index; // 转换为0-based索引

    // 检查图形类型
    if (dynamic_cast<Circle*>(shapes[index].get())) {
        int choice;
        do {
            cout << "\n===== 圆形修改选项 =====" << endl;
            cout << "1. 修改半径" << endl;
            cout << "2. 缩放圆形" << endl;
            cout << "0. 完成修改" << endl;
            cout << "=====================" << endl;
            cout << "请选择操作: ";
            cin >> choice;

            // 清除输入缓冲区
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1: {
                    double radius;
                    cout << "当前圆的半径为: " << dynamic_cast<Circle*>(shapes[index].get())->getRadius() << endl;
                    cout << "请输入新的半径: ";
                    cin >> radius;

                    try {
                        shapes[index] = make_unique<Circle>(radius);
                        cout << "圆形修改成功！" << endl;
                        cout << "○" << endl;
                    } catch (const InvalidShapeException& e) {
                        cout << "错误: " << e.what() << endl;
                    }
                    break;
                }
                case 2: {
                    double factor;
                    cout << "当前圆的半径为: " << dynamic_cast<Circle*>(shapes[index].get())->getRadius() << endl;
                    cout << "请输入缩放因子: ";
                    cin >> factor;

                    try {
                        unique_ptr<Circle> circle = make_unique<Circle>(dynamic_cast<Circle*>(shapes[index].get())->getRadius());
                        circle->scale(factor);
                        shapes[index] = move(circle);
                        cout << "圆形缩放成功！" << endl;
                        cout << "○" << endl;
                    } catch (const InvalidShapeException& e) {
                        cout << "错误: " << e.what() << endl;
                    }
                    break;
                }
                case 0:
                    cout << "完成修改。" << endl;
                    break;
                default:
                    cout << "无效的选择，请重试。" << endl;
            }
        } while (choice != 0);
    } else if (dynamic_cast<Rectangle*>(shapes[index].get())) {
        int choice;
        do {
            cout << "\n===== 矩形修改选项 =====" << endl;
            cout << "1. 修改尺寸" << endl;
            cout << "2. 缩放矩形" << endl;
            cout << "3. 旋转矩形" << endl;
            cout << "0. 完成修改" << endl;
            cout << "=====================" << endl;
            cout << "请选择操作: ";
            cin >> choice;

            // 清除输入缓冲区
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1: {
                    double width, height;
                    cout << "当前矩形的宽度为: " << dynamic_cast<Rectangle*>(shapes[index].get())->getWidth() << endl;
                    cout << "请输入新的宽度: ";
                    cin >> width;
                    cout << "当前矩形的高度为: " << dynamic_cast<Rectangle*>(shapes[index].get())->getHeight() << endl;
                    cout << "请输入新的高度: ";
                    cin >> height;

                    try {
                        shapes[index] = make_unique<Rectangle>(width, height);
                        cout << "矩形修改成功！" << endl;
                        cout << "□" << endl;
                    } catch (const InvalidShapeException& e) {
                        cout << "错误: " << e.what() << endl;
                    }
                    break;
                }
                case 2: {
                    double factor;
                    cout << "当前矩形的宽度为: " << dynamic_cast<Rectangle*>(shapes[index].get())->getWidth() << endl;
                    cout << "当前矩形的高度为: " << dynamic_cast<Rectangle*>(shapes[index].get())->getHeight() << endl;
                    cout << "请输入缩放因子: ";
                    cin >> factor;

                    try {
                        unique_ptr<Rectangle> rectangle = make_unique<Rectangle>(
                            dynamic_cast<Rectangle*>(shapes[index].get())->getWidth(),
                            dynamic_cast<Rectangle*>(shapes[index].get())->getHeight()
                        );
                        rectangle->scale(factor);
                        shapes[index] = move(rectangle);
                        cout << "矩形缩放成功！" << endl;
                        cout << "□" << endl;
                    } catch (const InvalidShapeException& e) {
                        cout << "错误: " << e.what() << endl;
                    }
                    break;
                }
                case 3: {
                    double angle;
                    cout << "当前矩形的旋转角度为: " << dynamic_cast<Rectangle*>(shapes[index].get())->getRotationAngle() << "°" << endl;
                    cout << "请输入旋转角度（度）: ";
                    cin >> angle;

                    try {
                        unique_ptr<Rectangle> rectangle = make_unique<Rectangle>(
                            dynamic_cast<Rectangle*>(shapes[index].get())->getWidth(),
                            dynamic_cast<Rectangle*>(shapes[index].get())->getHeight()
                        );
                        rectangle->setRotationAngle(dynamic_cast<Rectangle*>(shapes[index].get())->getRotationAngle());
                        rectangle->rotate(angle);
                        shapes[index] = move(rectangle);
                        cout << "矩形旋转成功！" << endl;
                        cout << "□" << endl;
                    } catch (const InvalidShapeException& e) {
                        cout << "错误: " << e.what() << endl;
                    }
                    break;
                }
                case 0:
                    cout << "完成修改。" << endl;
                    break;
                default:
                    cout << "无效的选择，请重试。" << endl;
            }
        } while (choice != 0);
    } else if (dynamic_cast<Triangle*>(shapes[index].get())) {
        int choice;
        do {
            cout << "\n===== 三角形修改选项 =====" << endl;
            cout << "1. 修改边长" << endl;
            cout << "2. 缩放三角形" << endl;
            cout << "3. 旋转三角形" << endl;
            cout << "0. 完成修改" << endl;
            cout << "=========================" << endl;
            cout << "请选择操作: ";
            cin >> choice;

            // 清除输入缓冲区
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1: {
                    double side1, side2, side3;
                    cout << "当前三角形的三条边长为: " 
                         << dynamic_cast<Triangle*>(shapes[index].get())->getSide1() << ", "
                         << dynamic_cast<Triangle*>(shapes[index].get())->getSide2() << ", "
                         << dynamic_cast<Triangle*>(shapes[index].get())->getSide3() << endl;
                    cout << "请输入第一条边长: ";
                    cin >> side1;
                    cout << "请输入第二条边长: ";
                    cin >> side2;
                    cout << "请输入第三条边长: ";
                    cin >> side3;

                    try {
                        shapes[index] = make_unique<Triangle>(side1, side2, side3);
                        cout << "三角形修改成功！" << endl;
                        cout << "△" << endl;
                    } catch (const InvalidShapeException& e) {
                        cout << "错误: " << e.what() << endl;
                    }
                    break;
                }
                case 2: {
                    double factor;
                    cout << "当前三角形的三条边长为: " 
                         << dynamic_cast<Triangle*>(shapes[index].get())->getSide1() << ", "
                         << dynamic_cast<Triangle*>(shapes[index].get())->getSide2() << ", "
                         << dynamic_cast<Triangle*>(shapes[index].get())->getSide3() << endl;
                    cout << "请输入缩放因子: ";
                    cin >> factor;

                    try {
                        unique_ptr<Triangle> triangle = make_unique<Triangle>(
                            dynamic_cast<Triangle*>(shapes[index].get())->getSide1(),
                            dynamic_cast<Triangle*>(shapes[index].get())->getSide2(),
                            dynamic_cast<Triangle*>(shapes[index].get())->getSide3()
                        );
                        triangle->scale(factor);
                        shapes[index] = move(triangle);
                        cout << "三角形缩放成功！" << endl;
                        cout << "△" << endl;
                    } catch (const InvalidShapeException& e) {
                        cout << "错误: " << e.what() << endl;
                    }
                    break;
                }
                case 3: {
                    double angle;
                    cout << "当前三角形的旋转角度为: " << dynamic_cast<Triangle*>(shapes[index].get())->getRotationAngle() << "°" << endl;
                    cout << "请输入旋转角度（度）: ";
                    cin >> angle;

                    try {
                        unique_ptr<Triangle> triangle = make_unique<Triangle>(
                            dynamic_cast<Triangle*>(shapes[index].get())->getSide1(),
                            dynamic_cast<Triangle*>(shapes[index].get())->getSide2(),
                            dynamic_cast<Triangle*>(shapes[index].get())->getSide3()
                        );
                        triangle->setRotationAngle(dynamic_cast<Triangle*>(shapes[index].get())->getRotationAngle());
                        triangle->rotate(angle);
                        shapes[index] = move(triangle);
                        cout << "三角形旋转成功！" << endl;
                        cout << "△" << endl;
                    } catch (const InvalidShapeException& e) {
                        cout << "错误: " << e.what() << endl;
                    }
                    break;
                }
                case 0:
                    cout << "完成修改。" << endl;
                    break;
                default:
                    cout << "无效的选择，请重试。" << endl;
            }
        } while (choice != 0);
    } else {
        cout << "未知图形类型，无法修改。" << endl;
    }
}

// 删除图形
void deleteShape(vector<unique_ptr<Shape>>& shapes) {
    if (shapes.empty()) {
        cout << "当前没有图形。" << endl;
        return;
    }

    displayAllShapes(shapes);

    int index;
    cout << "请输入要删除的图形序号: ";
    cin >> index;

    if (index < 1 || index > static_cast<int>(shapes.size())) {
        cout << "无效的图形序号。" << endl;
        return;
    }

    --index; // 转换为0-based索引

    shapes.erase(shapes.begin() + index);
    cout << "图形删除成功！" << endl;

    // 显示删除后的图形列表
    if (!shapes.empty()) {
        cout << "删除后的图形列表:" << endl;
        displayAllShapes(shapes);
    } else {
        cout << "所有图形已删除。" << endl;
    }
}

// 保存图形到文件
void saveToFile(const vector<unique_ptr<Shape>>& shapes) {
    if (shapes.empty()) {
        cout << "当前没有图形可保存。" << endl;
        return;
    }

    string filename;
    cout << "请输入要保存的文件名: ";
    cin >> filename;

    ofstream outFile(filename);
    if (!outFile) {
        cout << "无法创建文件: " << filename << endl;
        return;
    }

    // 写入图形数量
    outFile << shapes.size() << endl;

    // 遍历并写入每个图形的信息
    for (const auto& shape : shapes) {
        if (dynamic_cast<Circle*>(shape.get())) {
            // 圆形：标记为0，然后写入半径
            outFile << "0 " << dynamic_cast<Circle*>(shape.get())->getRadius() << endl;
        } else if (dynamic_cast<Rectangle*>(shape.get())) {
            // 矩形：标记为1，然后写入宽度、高度和旋转角度
            outFile << "1 " << dynamic_cast<Rectangle*>(shape.get())->getWidth()
                    << " " << dynamic_cast<Rectangle*>(shape.get())->getHeight()
                    << " " << dynamic_cast<Rectangle*>(shape.get())->getRotationAngle() << endl;
        } else if (dynamic_cast<Triangle*>(shape.get())) {
            // 三角形：标记为2，然后写入三条边长和旋转角度
            outFile << "2 " << dynamic_cast<Triangle*>(shape.get())->getSide1()
                    << " " << dynamic_cast<Triangle*>(shape.get())->getSide2()
                    << " " << dynamic_cast<Triangle*>(shape.get())->getSide3()
                    << " " << dynamic_cast<Triangle*>(shape.get())->getRotationAngle() << endl;
        }
    }

    outFile.close();
    cout << "图形已成功保存到文件: " << filename << endl;
}

// 从文件加载图形
void loadFromFile(vector<unique_ptr<Shape>>& shapes) {
    string filename;
    cout << "请输入要加载的文件名: ";
    cin >> filename;

    ifstream inFile(filename);
    if (!inFile) {
        cout << "无法打开文件: " << filename << endl;
        return;
    }

    // 清空当前图形列表
    shapes.clear();

    // 读取图形数量
    int count;
    inFile >> count;

    // 检查文件格式是否正确
    if (inFile.fail()) {
        cout << "文件格式错误：无法读取图形数量。" << endl;
        inFile.close();
        return;
    }

    // 读取每个图形的信息
    for (int i = 0; i < count; ++i) {
        int type;
        inFile >> type;

        if (inFile.fail()) {
            cout << "文件格式错误：无法读取图形类型。" << endl;
            break;
        }

        try {
            if (type == 0) { // 圆形
                double radius;
                inFile >> radius;
                if (inFile.fail()) {
                    cout << "文件格式错误：无法读取圆形半径。" << endl;
                    break;
                }
                shapes.push_back(make_unique<Circle>(radius));
            } else if (type == 1) { // 矩形
                double width, height, rotationAngle = 0;
                inFile >> width >> height;
                if (inFile >> rotationAngle) {
                    // 如果有旋转角度，读取它
                } else {
                    inFile.clear(); // 清除错误状态
                    inFile.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略当前行剩余内容
                }

                if (inFile.fail()) {
                    cout << "文件格式错误：无法读取矩形尺寸。" << endl;
                    break;
                }
                unique_ptr<Rectangle> rect = make_unique<Rectangle>(width, height);
                rect->setRotationAngle(rotationAngle);
                shapes.push_back(move(rect));
            } else if (type == 2) { // 三角形
                double side1, side2, side3, rotationAngle = 0;
                inFile >> side1 >> side2 >> side3;
                if (inFile >> rotationAngle) {
                    // 如果有旋转角度，读取它
                } else {
                    inFile.clear(); // 清除错误状态
                    inFile.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略当前行剩余内容
                }

                if (inFile.fail()) {
                    cout << "文件格式错误：无法读取三角形边长。" << endl;
                    break;
                }
                unique_ptr<Triangle> triangle = make_unique<Triangle>(side1, side2, side3);
                triangle->setRotationAngle(rotationAngle);
                shapes.push_back(move(triangle));
            } else {
                cout << "未知图形类型，跳过。" << endl;
                // 读取当前行的剩余内容，避免影响下一个图形的读取
                string line;
                getline(inFile, line);
            }
        } catch (const InvalidShapeException& e) {
            cout << "错误: " << e.what() << endl;
            break;
        }
    }

    inFile.close();
    cout << "成功从文件加载 " << shapes.size() << " 个图形。" << endl;
}

// 按类型筛选图形
void filterByType(const vector<unique_ptr<Shape>>& shapes) {
    if (shapes.empty()) {
        cout << "当前没有图形。" << endl;
        return;
    }

    cout << "\n===== 按类型筛选图形 =====" << endl;
    cout << "1. 圆形" << endl;
    cout << "2. 矩形" << endl;
    cout << "3. 三角形" << endl;
    cout << "请选择要筛选的图形类型: ";

    int choice;
    cin >> choice;

    cout << "\n筛选结果:" << endl;

    bool found = false;
    for (size_t i = 0; i < shapes.size(); ++i) {
        if ((choice == 1 && dynamic_cast<Circle*>(shapes[i].get())) ||
            (choice == 2 && dynamic_cast<Rectangle*>(shapes[i].get())) ||
            (choice == 3 && dynamic_cast<Triangle*>(shapes[i].get()))) {
            cout << "\n图形 #" << (i + 1) << ":" << endl;
            shapes[i]->display();
            cout << "\nUnicode字符画:" << endl;
            shapes[i]->drawAscii();
            found = true;
        }
    }

    if (!found) {
        cout << "没有找到匹配的图形。" << endl;
    }
    cout << "=========================" << endl;
}

// 按面积区间筛选图形
void filterByAreaRange(const vector<unique_ptr<Shape>>& shapes) {
    if (shapes.empty()) {
        cout << "当前没有图形。" << endl;
        return;
    }

    double minArea, maxArea;
    cout << "请输入最小面积: ";
    cin >> minArea;
    cout << "请输入最大面积: ";
    cin >> maxArea;

    cout << "\n===== 筛选结果 =====" << endl;

    bool found = false;
    for (size_t i = 0; i < shapes.size(); ++i) {
        double area = shapes[i]->getArea();
        if (area >= minArea && area <= maxArea) {
            cout << "\n图形 #" << (i + 1) << ":" << endl;
            shapes[i]->display();
            cout << "\nUnicode字符画:" << endl;
            shapes[i]->drawAscii();
            found = true;
        }
    }

    if (!found) {
        cout << "没有找到匹配的图形。" << endl;
    }
    cout << "=====================" << endl;
}

int main() {
    vector<unique_ptr<Shape>> shapes;
    int choice;

    while (true) {
        displayMenu();
        cin >> choice;

        // 清除输入缓冲区
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: { // 添加图形
                int addChoice;
                do {
                    displayAddMenu();
                    cin >> addChoice;

                    // 清除输入缓冲区
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch (addChoice) {
                        case 1:
                            addCircle(shapes);
                            break;
                        case 2:
                            addRectangle(shapes);
                            break;
                        case 3:
                            addTriangle(shapes);
                            break;
                        case 0:
                            cout << "返回主菜单..." << endl;
                            break;
                        default:
                            cout << "无效的选择，请重试。" << endl;
                    }
                } while (addChoice != 0);

                // 如果用户选择返回主菜单，不显示"按Enter键继续"
                if (addChoice == 0) {
                    continue;
                }
                break;
            }
            case 2: // 显示所有图形
                displayAllShapes(shapes);
                break;
            case 3: // 计算所有图形总面积
                calculateTotalArea(shapes);
                break;
            case 4: // 计算所有图形总周长
                calculateTotalPerimeter(shapes);
                break;
            case 5: // 修改图形
                modifyShape(shapes);
                break;
            case 6: // 删除图形
                deleteShape(shapes);
                break;
            case 7: // 从文件加载图形
                loadFromFile(shapes);
                break;
            case 8: // 按类型筛选图形
                filterByType(shapes);
                break;
            case 9: // 按面积区间筛选图形
                filterByAreaRange(shapes);
                break;
            case 0: // 退出系统
                cout << "感谢使用图形绘制与面积周长计算系统，再见！" << endl;
                return 0;
            default:
                cout << "无效的选择，请重试。" << endl;
        }

        // 添加暂停，让用户有时间查看结果
        cout << "\n按Enter键继续...";
        cin.get();
    }

    return 0;
}
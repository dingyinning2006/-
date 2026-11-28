# C++编译器
CXX = g++

# 编译选项
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

# 目标可执行文件
TARGET = shape_system

# 源文件
SRCS = Shape.cpp Circle.cpp Rectangle.cpp Triangle.cpp main.cpp

# 目标文件
OBJS = $(SRCS:.cpp=.o)

# 默认目标
all: $(TARGET)

# 链接目标文件生成可执行文件
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# 编译源文件生成目标文件
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 运行程序
run: $(TARGET)
	./$(TARGET)

# 清理生成的文件
clean:
	rm -f $(OBJS) $(TARGET)

# 伪目标
.PHONY: all clean run

#include <gtest/gtest.h>
#include "Figure.h"
#include "Pentagon.h"
#include "Hexagon.h"
#include "Octagon.h"
#include <sstream>
#include <vector>

// Базовый класс для тестов фигур
class FigureTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Общие точки для тестов
        pentagon_points = {
            {0.0, 1.0}, {0.951, 0.309}, {0.587, -0.809},
            {-0.587, -0.809}, {-0.951, 0.309}
        };
        
        hexagon_points = {
            {1.0, 0.0}, {0.5, 0.866}, {-0.5, 0.866},
            {-1.0, 0.0}, {-0.5, -0.866}, {0.5, -0.866}
        };
        
        octagon_points = {
            {1.0, 0.0}, {0.707, 0.707}, {0.0, 1.0}, {-0.707, 0.707},
            {-1.0, 0.0}, {-0.707, -0.707}, {0.0, -1.0}, {0.707, -0.707}
        };
    }
    
    std::vector<Point> pentagon_points;
    std::vector<Point> hexagon_points;
    std::vector<Point> octagon_points;
};

TEST_F(FigureTest, PentagonDefaultConstructor) {
    Pentagon pentagon;
    // Проверяем, что создался с 5 точками
    EXPECT_NO_THROW(pentagon.centre());
}

TEST_F(FigureTest, PentagonInvalidPoints) {
    std::vector<Point> invalid_points = {{0,0}, {1,1}}; // Всего 2 точки
    EXPECT_THROW(Pentagon invalid_pentagon(invalid_points), std::invalid_argument);
}

TEST_F(FigureTest, PentagonArea) {
    Pentagon pentagon(pentagon_points);
    double area = static_cast<double>(pentagon);
    EXPECT_GT(area, 0.0);  // Площадь должна быть положительной
    
    // Правильный пятиугольник с радиусом 1
    double expected_area = 2.377; // Примерная площадь
    EXPECT_NEAR(area, expected_area, 0.1);
}

TEST_F(FigureTest, PentagonCentre) {
    Pentagon pentagon(pentagon_points);
    Point center = pentagon.centre();
    
    // Центр должен быть в начале координат для симметричного пятиугольника
    EXPECT_NEAR(center.x, 0.0, 0.001);
    EXPECT_NEAR(center.y, 0.0, 0.001);
}

TEST_F(FigureTest, HexagonArea) {
    Hexagon hexagon(hexagon_points);
    double area = static_cast<double>(hexagon);
    EXPECT_GT(area, 0.0);
    
    // Правильный шестиугольник с радиусом 1
    double expected_area = 2.598; // (3√3)/2
    EXPECT_NEAR(area, expected_area, 0.1);
}

TEST_F(FigureTest, HexagonCentre) {
    Hexagon hexagon(hexagon_points);
    Point center = hexagon.centre();
    
    EXPECT_NEAR(center.x, 0.0, 0.001);
    EXPECT_NEAR(center.y, 0.0, 0.001);
}

TEST_F(FigureTest, OctagonArea) {
    Octagon octagon(octagon_points);
    double area = static_cast<double>(octagon);
    EXPECT_GT(area, 0.0);
    
    // Правильный восьмиугольник с радиусом 1
    double expected_area = 2.828; // 2√2
    EXPECT_NEAR(area, expected_area, 0.1);
}

// Тесты ввода-вывода
TEST_F(FigureTest, PentagonInputOutput) {
    Pentagon pentagon1(pentagon_points);
    
    std::stringstream ss;
    ss << pentagon1;
    
    Pentagon pentagon2;
    ss >> pentagon2;
    
    EXPECT_TRUE(pentagon1 == pentagon2);
}

TEST_F(FigureTest, HexagonInputOutput) {
    Hexagon hexagon1(hexagon_points);
    
    std::stringstream ss;
    ss << hexagon1;
    
    Hexagon hexagon2;
    ss >> hexagon2;
    
    EXPECT_TRUE(hexagon1 == hexagon2);
}

TEST_F(FigureTest, OctagonInputOutput) {
    Octagon octagon1(octagon_points);
    
    std::stringstream ss;
    ss << octagon1;
    
    Octagon octagon2;
    ss >> octagon2;
    
    EXPECT_TRUE(octagon1 == octagon2);
}

// Тесты операторов присваивания
TEST_F(FigureTest, PentagonCopyAssignment) {
    Pentagon pentagon1(pentagon_points);
    Pentagon pentagon2;
    
    pentagon2 = pentagon1;
    EXPECT_TRUE(pentagon1 == pentagon2);
}

TEST_F(FigureTest, PentagonMoveAssignment) {
    Pentagon pentagon1(pentagon_points);
    Pentagon pentagon2;
    
    pentagon2 = std::move(pentagon1);
    EXPECT_GT(static_cast<double>(pentagon2), 0.0);
}

TEST_F(FigureTest, HexagonCopyAssignment) {
    Hexagon hexagon1(hexagon_points);
    Hexagon hexagon2;
    
    hexagon2 = hexagon1;
    EXPECT_TRUE(hexagon1 == hexagon2);
}

// Тесты оператора double
TEST_F(FigureTest, DoubleConversion) {
    Pentagon pentagon(pentagon_points);
    double area1 = static_cast<double>(pentagon);
    double area2 = static_cast<double>(pentagon);
    
    EXPECT_DOUBLE_EQ(area1, area2);
}

// Тесты равенства фигур
TEST_F(FigureTest, EqualityDifferentTypes) {
    Pentagon pentagon(pentagon_points);
    Hexagon hexagon(hexagon_points);
    
    EXPECT_FALSE(pentagon == hexagon);
}

TEST_F(FigureTest, PentagonEquality) {
    Pentagon pentagon1(pentagon_points);
    Pentagon pentagon2(pentagon_points);
    
    EXPECT_TRUE(pentagon1 == pentagon2);
    
    // Изменяем одну точку
    std::vector<Point> different_points = pentagon_points;
    different_points[0] = {2.0, 2.0};
    Pentagon pentagon3(different_points);
    
    EXPECT_FALSE(pentagon1 == pentagon3);
}

// Тест исключений при вводе
TEST_F(FigureTest, InputException) {
    Pentagon pentagon;
    std::stringstream ss("invalid data");
    
    EXPECT_THROW(ss >> pentagon, std::runtime_error);
}

// Тест полиморфизма
TEST_F(FigureTest, Polymorphism) {
    std::vector<std::unique_ptr<Figure>> figures;
    figures.push_back(std::make_unique<Pentagon>(pentagon_points));
    figures.push_back(std::make_unique<Hexagon>(hexagon_points));
    figures.push_back(std::make_unique<Octagon>(octagon_points));
    
    double total_area = 0.0;
    for (const auto& figure : figures) {
        total_area += static_cast<double>(*figure);
        Point center = figure->centre();
        EXPECT_NEAR(center.x, 0.0, 0.001);
        EXPECT_NEAR(center.y, 0.0, 0.001);
    }
    
    EXPECT_GT(total_area, 0.0);
}

// Тест на корректность вычисления центра
TEST_F(FigureTest, CentreCalculation) {
    // Создаем смещенный пятиугольник
    std::vector<Point> shifted_points;
    for (const auto& point : pentagon_points) {
        shifted_points.push_back({point.x + 2.0, point.y + 3.0});
    }
    
    Pentagon shifted_pentagon(shifted_points);
    Point center = shifted_pentagon.centre();
    
    EXPECT_NEAR(center.x, 2.0, 0.001);
    EXPECT_NEAR(center.y, 3.0, 0.001);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
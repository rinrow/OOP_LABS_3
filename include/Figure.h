#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include <vector>

struct Point {
    double x;
    double y;
};

bool operator==(const Point& a, const Point& b);

class Figure {    
    friend std::istream& operator>>(std::istream& is, Figure& figure);
    friend std::ostream& operator<<(std::ostream& os, const Figure& figure);

    friend bool operator==(const Figure& figure_1, const Figure& figure_2);
    
public:
    virtual Point centre() const;
    explicit operator double() const;

    virtual ~Figure() = default;
    
protected: 
    virtual std::istream& read(std::istream& is);
    virtual std::ostream& print(std::ostream& os) const;
    double area() const;

    virtual bool equal(const Figure& other) const = 0;

    int n;
    std::vector<Point> dots;
};

std::istream& operator>>(std::istream& is, Figure& figure);
std::ostream& operator<<(std::ostream& os, const Figure& figure);

bool operator==(const Figure& figure_1, const Figure& figure_2);

#endif
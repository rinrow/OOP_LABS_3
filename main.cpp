#include <iostream>
#include "./include/Figure.h"
#include "./include/Pentagon.h"
#include "./include/Hexagon.h"
#include "./include/Octagon.h"

using namespace std;

void delFigure(Figure** figures, int &n, int index) {
    if (index < 0 || index >= n) {
        throw out_of_range("Индекс вышел за границу");
    }
    delete figures[index];
    for (int i = index; i < n - 1; ++i) {
        figures[i] = figures[i + 1];
    }
    figures[n - 1] = nullptr;
    --n;
}

double totArea(Figure** figures, int n) {
    double result = 0;
    for (int i = 0; i < n; ++i) {
        result += static_cast<double>(*figures[i]);
    }
    return result;
}

void printAllFigures(Figure** figures, int n) {
    cout << "\n=== ИНФОРМАЦИЯ О ВСЕХ ФИГУРАХ ===\n";
    for (int i = 0; i < n; ++i) {
        cout << "Фигура #" << i + 1 << ":\n";
        cout << "Точки:\n" << *figures[i] << "\n"; 
        
        Point center = figures[i]->centre();
        cout << "Геометрический центр: (" << center.x << ", " << center.y << ")" << endl;
        
        double area = static_cast<double>(*figures[i]);
        cout << "Площадь: " << area << endl;
        cout << "------------------------" << endl;
    }
}

void program() {
    int sizes[3];
    cout << "Введите количество 5 угольников\n"; 
    cin >> sizes[0];
    cout << "Введите количество 6 угольников\n"; 
    cin >> sizes[1];
    cout << "Введите количество 8 угольников\n"; 
    cin >> sizes[2];
    int n = sizes[0] + sizes[1] + sizes[2];
    Figure **figures = new Figure*[n];
    int ind = 0;
    cout << "Введите 5 угольники. Точки вводятся по часовой стрелке\n"; 
    for(int i = 0; i < sizes[0]; i++) {
        Pentagon *p = new Pentagon();
        cin >> *p;
        figures[ind++] = p;
    }
    cout << "Введите 6 угольники. Точки вводятся по часовой стрелке\n"; 
    for(int i = 0; i < sizes[1]; i++) {
        Hexagon *p = new Hexagon();
        cin >> *p;
        figures[ind++] = p;
    }
    cout << "Введите 8 угольники. Точки вводятся по часовой стрелке\n"; 
    for(int i = 0; i < sizes[2]; i++) {
        Octagon *p = new Octagon();
        cin >> *p;
        figures[ind++] = p;
    }

    printAllFigures(figures, n);
    
    cout << "ОБЩАЯ ПЛОЩАДЬ ВСЕХ ФИГУР: " << totArea(figures, n) << endl;

    delFigure(figures, n, 0);
    // delFigure(figures, n, -1); // Выход за границу

    cout << "После удаления фигуры по индексу 0\n";
    printAllFigures(figures, n);
    
    cout << "ОБЩАЯ ПЛОЩАДЬ ВСЕХ ФИГУР: " << totArea(figures, n) << endl;

    cout << "Cравнение всех фигур\n";
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cout << "Сравнение фигур по индексу " << i << " и по индексу " << j << "\n";
            cout << "Результат - " << (*figures[i] == *figures[j]) << "\n\n"; // переопределенная функция сравнения
        }
    }
    for(int i = 0; i < n; ++i) {
        delete figures[i];
    }
    delete figures;
}

int main() {
    program();
    return 0;
}
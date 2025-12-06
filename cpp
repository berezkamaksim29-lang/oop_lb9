#include <iostream>
using namespace std;

class Shape {
protected:
    double x, y;      
    double angle;     
    double scale;     

public:
    Shape(double cx = 0, double cy = 0, double a = 0, double s = 1)
        : x(cx), y(cy), angle(a), scale(s) {
    }

    virtual void show() = 0;           
    virtual void hide() = 0;           
    virtual void rotate(double deg) = 0; 
    virtual void move(double dx, double dy) = 0; 

    virtual ~Shape() {} 
};

class Triangle : public Shape {
private:
    double vertexX[3], vertexY[3]; 

public:
    Triangle(double cx, double cy, double a = 0, double s = 1)
        : Shape(cx, cy, a, s) {
        vertexX[0] = cx - 1; vertexY[0] = cy - 1;
        vertexX[1] = cx + 1; vertexY[1] = cy - 1;
        vertexX[2] = cx;     vertexY[2] = cy + 1;
    }

    void show() override {
        cout << "Трикутник на координатах: ";
        for (int i = 0; i < 3; i++)
            cout << "(" << vertexX[i] << "," << vertexY[i] << ") ";
        cout << "\n";
    }

    void hide() override {
        cout << "Трикутник зник з екрана.\n";
    }

    void rotate(double deg) override {
        angle += deg;
        cout << "Трикутник повернуто на " << deg << " градусiв. Поточний кут: " << angle << "\n";
    }

    void move(double dx, double dy) override {
        x += dx; y += dy;
        for (int i = 0; i < 3; i++) {
            vertexX[i] += dx;
            vertexY[i] += dy;
        }
        cout << "Трикутник пересунуто на вектор (" << dx << "," << dy << ")\n";
    }
};

int main() {
    setlocale(LC_ALL, "ukr");
    double cx, cy, angle, scale;

    cout << "Введiть координати центра трикутника (x y): ";
    cin >> cx >> cy;

    cout << "Введiть початковий кут повороту (градуси): ";
    cin >> angle;

    cout << "Введiть масштабний фактор: ";
    cin >> scale;

    Triangle t(cx, cy, angle, scale);

    int choice;
    do {
        cout << "\nОберiть дiю:\n";
        cout << "1 - Показати трикутник\n";
        cout << "2 - Зробити трикутник невидимим\n";
        cout << "3 - Повернути трикутник\n";
        cout << "4 - Пересунути трикутник\n";
        cout << "0 - Вихiд\n";
        cout << "Ваш вибiр: ";
        cin >> choice;

        switch (choice) {
        case 1:
            t.show();
            break;
        case 2:
            t.hide();
            break;
        case 3: {
            double deg;
            cout << "Введiть кут для повороту: ";
            cin >> deg;
            t.rotate(deg);
            break;
        }
        case 4: {
            double dx, dy;
            cout << "Введiть вектор пересування (dx dy): ";
            cin >> dx >> dy;
            t.move(dx, dy);
            break;
        }
        case 0:
            cout << "Вихiд з програми.\n";
            break;
        default:
            cout << "Невiрний вибiр.\n";
        }

    } while (choice != 0);

    return 0;
}

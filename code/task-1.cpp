#include <iostream>
#include <cmath>

#define EPS 1e-9

using namespace std;

class Parabola {
private:
  double a, b, c;

public:
  Parabola(double a = 0, double b = 0, double c = 0)
      : a(a), b(b), c(c)
    {
      if (abs(a) < EPS) {
        throw invalid_argument(
          "Коэффициент a не может быть равен 0: "
          "y = b*x + c — это не парабола."
        );
      }
      cout << "[Конструктор] Парабола создана: a=" << a
           << ", b=" << b << ", c=" << c << endl;
    }

  ~Parabola() {
    cout << "[Деструктор] Парабола (a=" << a
         << ", b=" << b << ", c=" << c << ") уничтожена." << endl;
    }

  void printEquation() {
    cout << "y = ";

    // Член a*x^2
    if (abs(a - 1) < EPS)
        cout << "x^2";
    else if (abs(a + 1) < EPS)
      cout << "-x^2";
    else
      cout << a << "*x^2";

    // Член b*x
    if (abs(b) > EPS) {
      if (b > 0)
        cout << " + ";
      else
        cout << " - ";

      if (abs(b) - 1 < EPS)
        cout << "x";
      else
        cout << abs(b) << "*x";
    }

    // Свободный член c
    if (abs(c) > EPS) {
      if (c > 0)
        cout << " + " << c;
      else
        cout << " - " << abs(c);
    }

    if (abs(a) < EPS && abs(b) < EPS && abs(c) < EPS)
      cout << "0";

    cout << endl;
  }

  double extremum() {
    double x_vertex = -b / (2.0 * a);
    double y_vertex = a * x_vertex * x_vertex + b * x_vertex + c;

    if (a > 0)
      cout << "min: y(" << x_vertex << ") = " << y_vertex << endl;
    else
      cout << "max: y(" << x_vertex << ") = " << y_vertex << endl;
    return y_vertex;
  }

  // Проверка совпадения двух парабол
  bool operator==(Parabola& other) {
    return (abs(a - other.a) < EPS) && ((b - other.b) < EPS) && ((c - other.c) < EPS);
  }

  // Проверка пересечения двух парабол
  bool operator/(Parabola& other) {
    // a*x^2 + b*x + c  =  d*x^2 + e*x + f
    // (a-d)*x^2 + (b-e)*x + (c-f) = 0
    double A = a - other.a;
    double B = b - other.b;
    double C = c - other.c;

    if (abs(A) < EPS) {
      if (abs(B) < EPS) {
        return (abs(C) < EPS);
      }
      return true;
    }

    double D = B * B - 4.0 * A * C;
    return (D >= 0);
  }
};


int main() {
  double a, b, c, d, e, f;

  cout << "Введите коэффициенты первой параболы: y = a*x^2 + b*x + c" << endl;
  cout << "a = ";  cin >> a;
  cout << "b = ";  cin >> b;
  cout << "c = ";  cin >> c;
  cout << endl;

  cout << "Введите коэффициенты второй параболы: y = d*x^2 + e*x + f" << endl;
  cout << "d = ";  cin >> d;
  cout << "e = ";  cin >> e;
  cout << "f = ";  cin >> f;
  cout << endl;

  Parabola p1(a, b, c);
  Parabola p2(d, e, f);
  cout << endl;

  p1.printEquation();
  p1.extremum();
  cout << endl;

  p2.printEquation();
  p2.extremum();
  cout << endl;

  if (p1 == p2) {
    cout << "Параболы y1 и y2 совпадают." << endl;
  } else {
    cout << "Параболы y1 и y2 не совпадают." << endl;
    if (p1 / p2) {
      cout << "Параболы y1 и y2 пересекаются." << endl;
    } else {
      cout << "Параболы y1 и y2 не пересекаются." << endl;
    }
  }
  return 0;
}

#include <iostream>
#include <cmath>

#define EPS 1e-9

using namespace std;

class Triangle {
protected:
  double a, b, c;

public:
  Triangle(double a = 1, double b = 1, double c = 1)
      : a(a), b(b), c(c)
    {
      if (!exists()) {
        throw invalid_argument(
          "Треугольника с такими сторонами не существует."
        );
      }
      cout << "[Конструктор] Треугольник создан: a=" << a
           << ", b=" << b << ", c=" << c << endl;
    }

  ~Triangle() {
    cout << "[Деструктор] Треугольник (a=" << a
         << ", b=" << b << ", c=" << c << ") уничтожен." << endl;
    }

  bool exists() {
    return (a > 0 && b > 0 && c > 0) &&
           (a + b > c) && (a + c > b) && (b + c > a);
  }

  double getPerimeter() {
    return a + b + c;
  }

  double getArea() {
    double p = getPerimeter() / 2.0;
    return sqrt(p * (p - a) * (p - b) * (p - c));
  }

  double getAngleA() {
    double cosA = (b * b + c * c - a * a) / (2.0 * b * c);
    // Защита от ошибок округления при вычислении арккосинуса
    if (cosA > 1.0) cosA = 1.0;
    if (cosA < -1.0) cosA = -1.0;
    return acos(cosA) * 180.0 / M_PI;
  }

  double getAngleB() {
    double cosB = (a * a + c * c - b * b) / (2.0 * a * c);
    if (cosB > 1.0) cosB = 1.0;
    if (cosB < -1.0) cosB = -1.0;
    return acos(cosB) * 180.0 / M_PI;
  }

  double getAngleC() {
    double cosC = (a * a + b * b - c * c) / (2.0 * a * b);
    if (cosC > 1.0) cosC = 1.0;
    if (cosC < -1.0) cosC = -1.0;
    return acos(cosC) * 180.0 / M_PI;
  }

  void printInfo() {
    cout << "Стороны: a=" << a << ", b=" << b << ", c=" << c << endl;
    cout << "Углы (в градусах): A=" << getAngleA() << ", B=" << getAngleB()
         << ", C=" << getAngleC() << endl;
    cout << "Периметр: " << getPerimeter() << endl;
    cout << "Площадь: " << getArea() << endl;
  }
};

class RightTriangle : public Triangle {
public:
  RightTriangle(double a = 3, double b = 4, double c = 5)
      : Triangle(a, b, c)
    {
      double max_side = max({a, b, c});
      double sum_sq = a * a + b * b + c * c - max_side * max_side;

      if (abs(sum_sq - max_side * max_side) > EPS) {
        throw invalid_argument(
          "Треугольник не является прямоугольным."
        );
      }
      cout << "[Конструктор] Прямоугольный треугольник создан: a=" << a
           << ", b=" << b << ", c=" << c << endl;
    }

  ~RightTriangle() {
    cout << "[Деструктор] Прямоугольный треугольник (a=" << a
         << ", b=" << b << ", c=" << c << ") уничтожен." << endl;
    }

  bool isRight() {
    double max_side = max({a, b, c});
    double sum_sq = a * a + b * b + c * c - max_side * max_side;
    return abs(sum_sq - max_side * max_side) < EPS;
  }

  double getHypotenuse() {
    return max({a, b, c});
  }

  void printInfo() {
    Triangle::printInfo();
    cout << "Тип: Прямоугольный треугольник" << endl;
    cout << "Гипотенуза: " << getHypotenuse() << endl;
  }
};


int main() {
  int N, M;

  cout << "Введите количество обычных треугольников N: ";
  if (!(cin >> N) || N <= 0) {
    cout << "Некорректное число N." << endl;
    return 1;
  }

  cout << "Введите количество прямоугольных треугольников M: ";
  if (!(cin >> M) || M <= 0) {
    cout << "Некорректное число M." << endl;
    return 1;
  }

  // Используем массивы указателей для корректной работы с полиморфными объектами
  // и чтобы избежать множественных вызовов конструкторов/деструкторов по умолчанию
  Triangle** triangles = new Triangle*[N];
  RightTriangle** rightTriangles = new RightTriangle*[M];

  cout << "\n--- Ввод N обычных треугольников ---" << endl;
  for (int i = 0; i < N; i++) {
    double a, b, c;
    while (true) {
      cout << "Введите 3 стороны для треугольника №" << i + 1 << ": ";
      cin >> a >> b >> c;
      try {
        triangles[i] = new Triangle(a, b, c);
        break;
      } catch (invalid_argument& e) {
        cout << "Ошибка: " << e.what() << "\nПопробуйте еще раз.\n" << endl;
      }
    }
  }

  cout << "\n--- Ввод M прямоугольных треугольников ---" << endl;
  for (int i = 0; i < M; i++) {
    double a, b, c;
    while (true) {
      cout << "Введите 3 стороны для прямоугольного треугольника №" << i + 1 << ": ";
      cin >> a >> b >> c;
      try {
        rightTriangles[i] = new RightTriangle(a, b, c);
        break;
      } catch (invalid_argument& e) {
        cout << "Ошибка: " << e.what() << "\nПопробуйте еще раз.\n" << endl;
      }
    }
  }

  int maxAreaIdx = -1;
  double maxArea = -1.0;
  for (int i = 0; i < N; i++) {
    double area = triangles[i]->getArea();
    if (area > maxArea) {
      maxArea = area;
      maxAreaIdx = i;
    }
  }

  int minHyM_PIdx = -1;
  double minHyp = 1e18;
  for (int i = 0; i < M; i++) {
    double hyp = rightTriangles[i]->getHypotenuse();
    if (hyp < minHyp) {
      minHyp = hyp;
      minHyM_PIdx = i;
    }
  }

  cout << "\n--- Результаты ---" << endl;
  if (N > 0 && maxAreaIdx != -1) {
    cout << "Треугольник с максимальной площадью (№" << maxAreaIdx + 1 << "):" << endl;
    triangles[maxAreaIdx]->printInfo();
  }

  if (M > 0 && minHyM_PIdx != -1) {
    cout << "Прямоугольный треугольник с наименьшей гипотенузой (№" << minHyM_PIdx + 1 << "):" << endl;
    rightTriangles[minHyM_PIdx]->printInfo();
  }

  cout << "\nОчистка памяти" << endl;
  for (int i = 0; i < N; i++) delete triangles[i];
  for (int i = 0; i < M; i++) delete rightTriangles[i];
  delete[] triangles;
  delete[] rightTriangles;

  return 0;
}

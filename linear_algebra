#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
class Vector {
  std::vector<double> v;

public:
  // implementirane metode

  explicit Vector(int n) { // konstruktor sa cjelobrojnim parametrom
    if (n <= 0) {
      throw std::range_error("Bad dimension");
    } else {
      v.resize(n);
      for (int i = 0; i < n; i++)
        v[i] = 0;
    }
  }
  // sekvencijski konstruktor
  Vector(std::initializer_list<double> l) : v(l) {
    if (l.size() == 0) {
      throw std::range_error("Bad dimension");
    }
  }
  // broj elemenata u vektoru
  int NElems() const { return v.size(); }

  // operator pristupa elementima indeksacijom
  double &operator[](int i) { return v[i]; }

  // operator pristupa elementima indeksacijom br.2
  double operator[](int i) const { return v[i]; };

  // operator pristupa elementima za indeksacijom od jedinice
  double &operator()(int i) {
    if (i <= 0 || i > v.size())
      throw std::range_error("Invalid index");
    return v[i - 1];
  }

  // operator pristupa elementima za indeksacijom od jedinice
  double operator()(int i) const {
    if (i <= 0 || i > v.size())
      throw std::range_error("Invalid index");
    return v[i - 1];
  }

  // funkcija koja vraca euklidsku normu vektora
  double Norm() const {
    double suma = 0;
    for (int i = 0; i < v.size(); i++)
      suma += v[i] * v[i];
    return std::sqrt(suma);
  }

  // potpuno ista kao Norm samo je prijateljska funkcija
  friend double VectorNorm(const Vector &v) { return v.Norm(); };

  // funkcija bitna za greske u kasnijim zadacima
  double GetEpsilon() const {
    return 10.0 * Norm() * std::numeric_limits<double>::epsilon();
  }

  // ispis elemenata vektora
  void Print(char separator = '\n', double eps = -1) const {
    if (eps < 0)
      eps = GetEpsilon();

    for (int i = 0; i < v.size(); i++) {
      double vrijednost;
      if (std::fabs(v[i]) < eps)
        vrijednost = 0;
      else
        vrijednost = v[i];

      std::cout << vrijednost;

      if (separator == '\n') {
        std::cout << separator;
      } else {
        if (i != v.size() - 1)
          std::cout << separator;
      }
    }
  }

  // izracun velicine drugih vektora
  int size() const { return v.size(); }

  // prijateljska funkcija za ispis vektora poziva prethodnu print funkciju 
  friend void PrintVector(const Vector &vec, char separator = '\n',
                          double eps = -1) {
    vec.Print(separator, eps);
  }

  // operatorske funkcije

  // implementirana izvan klase
  friend Vector operator+(const Vector &v1, const Vector &v2);

  Vector &operator+=(const Vector &v) {
    if (size() != v.size())
      throw std::domain_error("Incompatible formats");
    for (int i = 0; i < size(); i++)
      this->v[i] += v[i];
    return *this;
  }

  // implementirana izvan klase
  friend Vector operator-(const Vector &v1, const Vector &v2);
  Vector &operator-=(const Vector &v) {
    if (size() != v.size())
      throw std::domain_error("Incompatible formats");

    for (int i = 0; i < size(); i++)
      this->v[i] -= v[i];

    return *this;
  }

  friend Vector operator*(double s, const Vector &v) {
    Vector v3(v.size());
    for (int i = 0; i < v.size(); i++)
      v3[i] = s * v[i];
    return v3;
  }
  friend Vector operator*(const Vector &v, double s) {
    Vector v3(v.size());
    for (int i = 0; i < v.size(); i++)
      v3[i] = s * v[i];
    return v3;
  }
  // implementirana izvan klase
  Vector &operator*=(double s);

  friend double operator*(const Vector &v1, const Vector &v2) {
    if (v1.size() != v2.size())
      throw std::domain_error("Incompatible formats");
    double suma = 0;
    for (int i = 0; i < v1.size(); i++)
      suma += v1[i] * v2[i];
    return suma;
  }
  friend Vector operator/(const Vector &v, double s) {
    if (s == 0)
      throw std::domain_error("Division by zero");
    Vector v3(v.size());
    for (int i = 0; i < v.size(); i++)
      v3[i] = v[i] / s;
    return v3;
  }
  Vector &operator/=(double s);
};

// funkcije imeplementirane izvan klase
Vector operator+(const Vector &v1, const Vector &v2) {
  if (v1.size() != v2.size())
    throw std::domain_error("Incompatible formats");
  Vector v3(v1.size());
  for (int i = 0; i < v1.size(); i++)
    v3[i] = v1[i] + v2[i];
  return v3;
}

Vector operator-(const Vector &v1, const Vector &v2) {
  if (v1.size() != v2.size())
    throw std::domain_error("Incompatible formats");
  Vector v3(v1.size());
  for (int i = 0; i < v1.size(); i++)
    v3[i] = v1[i] - v2[i];
  return v3;
}
Vector &Vector::operator*=(double s) {
  for (int i = 0; i < size(); i++)
    this->v[i] *= s;

  return *this;
}

Vector &Vector::operator/=(double s) {
  if (s == 0)
    throw std::domain_error("Division by zero");

  for (int i = 0; i < size(); i++)
    this->v[i] /= s;

  return *this;
}

// naredna klasa Matrix

class Matrix {
  std::vector<std::vector<double>> matrica;

public:
  // implementirane metode

  // konstruktor sa dva parametra
  Matrix(int m, int n) {
    if (m <= 0 || n <= 0)
      throw std::range_error("Bad dimension");
    else {
      matrica.resize(m);
      for (int i = 0; i < m; i++)
        matrica[i].resize(n);
      for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
          matrica[i][j] = 0;
    }
  };
  // konstruktor sa vektorskim parametrom
  Matrix(const Vector &v) {
    matrica.resize(v.size());
    for (int i = 0; i < v.size(); i++)
      matrica[i].resize(1);
    for (int i = 0; i < v.size(); i++)
      matrica[i][0] = v[i];
  };

  // sekvencijski konstruktor
  Matrix(std::initializer_list<std::vector<double>> l) {
    if (l.size() == 0)
      throw std::range_error("Bad dimension");

    int br_redova = l.size();
    int br_kolona = l.begin()->size();

    if (br_kolona == 0)
      throw std::range_error("Bad dimension");

    for (const auto &red : l) {
      if (red.size() == 0)
        throw std::range_error("Bad dimension"); 
      if (red.size() != br_kolona)
        throw std::logic_error("Bad matrix"); 
    }

    // Alociranje i kopiranje podataka
    matrica.resize(br_redova);
    int i = 0;
    for (const auto &red : l)
      matrica[i++] = red;
  }

  int NRows() const { return matrica.size(); };
  int NCols() const { return matrica[0].size(); };
  double *operator[](int i) { return &matrica[i][0]; };
  const double *operator[](int i) const { return &matrica[i][0]; };
  double &operator()(int i, int j) {
    if (i < 1 || j < 1 || i > matrica.size() || j > matrica[0].size())
      throw std::range_error("Invalid index");
    return matrica[i - 1][j - 1];
  }

  double operator()(int i, int j) const {
    if (i < 1 || j < 1 || i > matrica.size() || j > matrica[0].size())
      throw std::range_error("Invalid index");
    return matrica[i - 1][j - 1];
  }
  double Norm() const {
    double suma = 0;
    for (int i = 0; i < matrica.size(); i++)
      for (int j = 0; j < matrica[0].size(); j++)
        suma += matrica[i][j] * matrica[i][j];
    return std::sqrt(suma);
  };
  friend double MatrixNorm(const Matrix &m) { return m.Norm(); };
  double GetEpsilon() const {
    return 10.0 * Norm() * std::numeric_limits<double>::epsilon();
  };
  void Print(int width = 10, double eps = -1) const {
    if (eps < 0)
      eps = GetEpsilon();

    for (const auto &row : matrica) {
      for (double el : row) {
        if (std::fabs(el) < eps)
          el = 0;
        std::cout.width(width);
        std::cout << el;
      }
      std::cout << "\n";
    }
  }

  friend void PrintMatrix(const Matrix &m, int width = 10, double eps = -1) {
    m.Print(width, eps);
  }

  // implementacija operatorskih funkcija

  // operatori sabiranja
  Matrix &operator+=(const Matrix &m) {
    if (matrica.size() != m.matrica.size() ||
        matrica[0].size() != m.matrica[0].size())
      throw std::domain_error("Incompatible formats");
    for (int i = 0; i < matrica.size(); i++)
      for (int j = 0; j < matrica[0].size(); j++)
        matrica[i][j] += m.matrica[i][j];
    return *this;
  }

  friend Matrix operator+(Matrix m1, const Matrix &m2) { return m1 += m2; }

  // operatori oduzimanja
  Matrix &operator-=(const Matrix &m) {
    if (matrica.size() != m.matrica.size() ||
        matrica[0].size() != m.matrica[0].size())
      throw std::domain_error("Incompatible formats");
    for (int i = 0; i < matrica.size(); i++)
      for (int j = 0; j < matrica[0].size(); j++)
        matrica[i][j] -= m.matrica[i][j];
    return *this;
  }

  friend Matrix operator-(Matrix m1, const Matrix &m2) { return m1 -= m2; }

  // operatori mnozenja
  Matrix &operator*=(double s) {
    for (int i = 0; i < matrica.size(); i++)
      for (int j = 0; j < matrica[0].size(); j++)
        matrica[i][j] *= s;
    return *this;
  }

  friend Matrix operator*(const Matrix &m, double s) {
    Matrix result = m;
    result *= s;
    return result;
  }

  friend Matrix operator*(double s, const Matrix &m) { return m * s; }

  // operator matrica *matrica // pregledaj
  Matrix &operator*=(const Matrix &m) {
    *this = *this * m;
    return *this;
  }

  friend Matrix operator*(const Matrix &m1, const Matrix &m2) {
    if (m1.matrica[0].size() != m2.matrica.size())
      throw std::domain_error("Incompatible formats");

    int redovi = m1.matrica.size();
    int kolone = m2.matrica[0].size();
    int dimenzija = m1.matrica[0].size();

    Matrix rezultantna(redovi, kolone);

    for (size_t i = 0; i < redovi; i++)
      for (size_t j = 0; j < kolone; j++)
        for (size_t k = 0; k < dimenzija; k++)
          rezultantna[i][j] += m1[i][k] * m2[k][j];

    return rezultantna;
  }

  // operator matrica vektor
  friend Vector operator*(const Matrix &m, const Vector &v) {
    if (m.matrica[0].size() != v.NElems())
      throw std::domain_error("Incompatible formats");

    Vector rezultantna(m.matrica.size());
    for (int i = 0; i < m.matrica.size(); i++) {
      double sum = 0;
      for (int j = 0; j < m.matrica[0].size(); j++)
        sum += m.matrica[i][j] * v[j];
      rezultantna[i] = sum;
    }
    return rezultantna;
  }

  // transponovana matrica
  friend Matrix Transpose(const Matrix &m) {
    int redovi = m.matrica.size();
    int kolone = m.matrica[0].size();
    Matrix rezultantna(kolone, redovi);

    for (size_t i = 0; i < redovi; i++)
      for (size_t j = 0; j < kolone; j++)
        rezultantna[j][i] = m.matrica[i][j];

    return rezultantna;
  }

  void Transpose() {
    int redovi = matrica.size();
    int kolone = matrica[0].size();

    if (redovi == kolone) {
      for (int i = 0; i < redovi; i++) {
        for (int j = i + 1; j < kolone; j++) {
          std::swap(matrica[i][j], matrica[j][i]);
        }
      }
    } else {
      Matrix pomocna(kolone, redovi);
      for (size_t i = 0; i < redovi; i++)
        for (size_t j = 0; j < kolone; j++)
          pomocna[j][i] = matrica[i][j];
      matrica = pomocna.matrica;
    }
  }
};

int main() {
  try {
    Vector v1(3);                // konstruktor sa jednim parametrom
    Vector v2 = {1.0, 2.0, 3.0}; // sekvencijski konstruktor
    Vector v3(v2);               // kopiranje postojeceg vektora klase

    std::cout << "v1: ";
    v1.Print(',');
    std::cout << "\n";
    std::cout << "v2: ";
    v2.Print(',');
    std::cout << "\n";
    std::cout << "v3: ";
    v3.Print(',');
    std::cout << "\n";

    // testiranje operatorskih funkcija za klasu vektor
    v1 = v2;
    v1 += v2;
    std::cout << "v1 += v2: ";
    v1.Print(',');
    std::cout << "\n";
    v1 -= v2;
    std::cout << "v1 -= v2: ";
    v1.Print(',');
    std::cout << "\n";
    v1 *= 2;
    std::cout << "v1 *= 2: ";
    v1.Print(',');
    std::cout << "\n";
    v1 /= 2;
    std::cout << "v1 /= 2: ";
    v1.Print(',');
    std::cout << "\n";

    double proizvod = v2 * v3;
    std::cout << "v2 * v3 (dot product): " << proizvod << "\n";

    Vector v4 = 2 * v2;
    std::cout << "2 * v2: ";
    v4.Print(',');
    std::cout << "\n";

    Vector v5 = v2 / 2;
    std::cout << "v2 / 2: ";
    v5.Print(',');
    std::cout << "\n";

    Matrix m1(2, 3);                   // konstruktor sa dva parametra
    Matrix m2({{1, 2, 3}, {4, 5, 6}}); // sekvencijski konstruktor
    Matrix m3(v2);                     // vektor u matricu

    PrintMatrix(m2);
    std::cout << "\nMatrica vektora:\n";
    PrintMatrix(m3);

    // testiranje operatorskih funkcija za klasu matrica

    Matrix m4 = m2;
    m4 += m2;
    std::cout << "m4 += m2:\n";
    PrintMatrix(m4);

    m4 -= m2;
    std::cout << "m4 -= m2:\n";
    PrintMatrix(m4);

    m4 *= 2;
    std::cout << "m4 *= 2:\n";
    PrintMatrix(m4);

    Matrix m5 = m4 * 2;
    std::cout << "m4 * 2:\n";
    PrintMatrix(m5);

    Matrix m6 = {{1, 2}, {3, 4}, {5, 6}};
    Matrix m7 = {{1, 2, 3}, {4, 5, 6}};
    Matrix m8 = m6 * m7;
    std::cout << "m6 * m7:\n";
    PrintMatrix(m8);

    m6 *= m7;
    std::cout << "m6 *= m7:\n";
    PrintMatrix(m6);

    Vector v6 = m7 * v2;
    std::cout << "m7 * v2:\n";
    v6.Print(',');
    std::cout << "\n";

    // test transponovanja
    Matrix m9 = {{1, 2, 3}, {4, 5, 6}};
    std::cout << "Originalna matrica m9:\n";
    PrintMatrix(m9);

    Matrix m10 = Transpose(m9);
    std::cout << "Transponovana m9:\n";
    PrintMatrix(m10);

    m9.Transpose();
    std::cout << "m9 nakon transponovanja u mjestu\n";
    PrintMatrix(m9);

    Matrix m11 = {{1, 2}, {3, 4}};
    std::cout << "Kvadratna matrica m11:\n";
    PrintMatrix(m11);
    m11.Transpose();
    std::cout << "Kvadratna transponovana u mjestu:\n";
    PrintMatrix(m11);

    // hvatanje svih izuzetaka
  } catch (std::exception &e) {
    std::cout << "Exception: " << e.what() << "\n";
  }

  return 0;
}

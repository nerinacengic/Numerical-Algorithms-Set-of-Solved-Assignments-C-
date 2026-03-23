#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>
// Apstraktna klasa za interpolaciju
class AbstractInterpolator {
  mutable int index = -1;

protected:
  std::vector<std::pair<double, double>> kordinate;

  // funkcija koja vraca indeks intervala u kojem se nalazi prosljedjni argument
  int Locate(double x) const {
    if (index >= 1 && index < kordinate.size() &&
        x > kordinate[index - 1].first && x <= kordinate[index].first) {
      return index;
    } else if (index >= 0 && index < kordinate.size() - 1 &&
               x > kordinate[index].first && x <= kordinate[index + 1].first) {
      index++;
    } else if (index >= 2 && index < kordinate.size() &&
               x > kordinate[index - 2].first &&
               x <= kordinate[index - 1].first) {
      index--;
    } else if (x <= kordinate[0].first) {
      index = 0;
    } else if (x > kordinate.back().first) {
      index = kordinate.size();
    } else {
      index = std::lower_bound(kordinate.begin(), kordinate.end(), x,
                               [](const std::pair<double, double> &a,
                                  const double &x) { return a.first < x; }) -
              kordinate.begin();
    }
    return index;
  }

public:
  AbstractInterpolator(const std::vector<std::pair<double, double>> &data) {
    kordinate = data;

    std::sort(
        kordinate.begin(), kordinate.end(),
        [](const std::pair<double, double> &a,
           const std::pair<double, double> &b) { return a.first < b.first; });

    for (int i = 0; i < kordinate.size() - 1; i++)
      if (std::fabs(kordinate[i].first - kordinate[i + 1].first) <
          std::numeric_limits<double>::epsilon())
        throw std::domain_error("Invalid data set");
  }
  virtual double operator()(double x) const = 0;
};

// 1.izvedena klasa

class LinearInterpolator : public AbstractInterpolator {
public:
  LinearInterpolator(const std::vector<std::pair<double, double>> &data)
      : AbstractInterpolator(data) {} // konstruktor

  // operatorska funkcija
  double operator()(double x) const override {
    int index = Locate(x); // pronadji interval ;
    if (index != 0)
      index--;
    if (index == kordinate.size() - 1)
      index--;

    // forumla linearne interpolacije
    return ((kordinate[index + 1].first - x) /
            (kordinate[index + 1].first - kordinate[index].first)) *
               kordinate[index].second +
           ((x - kordinate[index].first) /
            (kordinate[index + 1].first - kordinate[index].first)) *
               kordinate[index + 1].second;
  }
};

// 2. izvedena klasa

class PolynomialInterpolator : public AbstractInterpolator {
  std::vector<double> nkoef;
  std::vector<double> dijagonala;

public:
  PolynomialInterpolator(const std::vector<std::pair<double, double>> &data)
      : AbstractInterpolator(data) {
    for (const std::pair<double, double> &d : data)
      nkoef.push_back(d.second);
    dijagonala.push_back(kordinate.back().second);
    for (int j = 0; j < kordinate.size() - 1; j++) {
      for (int i = kordinate.size() - 1; i >= j + 1; i--)
        nkoef[i] = (nkoef[i] - nkoef[i - 1]) /
                   (kordinate[i].first - kordinate[i - j - 1].first);
      dijagonala.push_back(nkoef.back());
    }
  }
  double operator()(double x) const override {
    double rezultat = nkoef.back();
    // racunjanje vrijednosti polinoma u tacki x
    for (int i = kordinate.size() - 2; i >= 0; i--)
      rezultat = rezultat * (x - kordinate[i].first) + nkoef[i];
    return rezultat;
  }
  // dodavanje nove tacke
  void AddPoint(const std::pair<double, double> &p) {
    for (const auto &tacka : kordinate)
      if (std::fabs(tacka.first - p.first) <
          std::numeric_limits<double>::epsilon())
        throw std::domain_error("Invalid point");
    // dodavanje nove tacke
    kordinate.push_back(p);
    dijagonala.resize(kordinate.size());
    double pomocna = dijagonala[0];
    dijagonala[0] = p.second;
    for (int j = 1; j < kordinate.size(); j++) {
      // racunanje novih vrijednosti dijagonale
      double razmjena = dijagonala[j];
      dijagonala[j] =
          (dijagonala[j - 1] - pomocna) /
          (kordinate.back().first - kordinate[kordinate.size() - 1 - j].first);
      pomocna = razmjena;
    }
    nkoef.push_back(dijagonala.back());
  }
  // koeficijenti
  std::vector<double> GetCoefficients() const {
    // racunanje koeficijenata polinoma
    std::vector<double> novi(kordinate.size()),
        koeficijenti_polinoma(kordinate.size());
    novi[0] = 1;
    for (int i = 0; i < kordinate.size() - 1; i++) {

      for (int j = 0; j <= i; j++)
        koeficijenti_polinoma[j] += nkoef[i] * novi[j];

      novi[i + 1] = novi[i];
      for (int j = i - 1; j >= 0; j--)
        novi[j + 1] = novi[j] - kordinate[i].first * novi[j + 1];
      novi[0] *= -kordinate[i].first;
    }

    for (int j = 0; j <= kordinate.size() - 1; j++)
      koeficijenti_polinoma[j] += nkoef.back() * novi[j];
    return koeficijenti_polinoma;
  }
};

// 3. izvedena klasa

class PiecewisePolynomialInterpolator : public AbstractInterpolator {
  // atributi klase
  int koeficijent_piecewise;
  int minimalna, maksimalna;

public:
  PiecewisePolynomialInterpolator(
      const std::vector<std::pair<double, double>> &data, int order)
      : AbstractInterpolator(data) {
    if (order >= data.size() || order <= 1)
      throw std::domain_error("Invalid order");
    koeficijent_piecewise = order;
    minimalna = koeficijent_piecewise / 2 + 1;
    maksimalna = data.size() - (koeficijent_piecewise / 2 + 1);
  }
  // operatorska funkcija
  double operator()(double x) const override {
    int interval = Locate(x);
    int velicina = kordinate.size();
    int index = interval;
    if (index < minimalna)
      index = minimalna;
    if (index > maksimalna)
      index = maksimalna;
    index -= 1;

    std::vector<std::pair<double, double>> temp;
    if (koeficijent_piecewise % 2 == 1) {
      for (int j = index - (koeficijent_piecewise - 1) / 2;
           j <= index + (koeficijent_piecewise + 1) / 2; j++)
        temp.push_back(kordinate.at(j));
    } else {
      for (int j = index - koeficijent_piecewise / 2;
           j <= index + koeficijent_piecewise / 2; j++)
        temp.push_back(kordinate.at(j));
    }
    // racunanje vrijednosti u tacki
    // velicina vektora
    velicina = temp.size();
    double suma = 0;
    // prolazimo kroz sve tacke
    for (int k = 0; k < velicina; k++) {
      double pomocni = temp.at(k).second;
      for (int m = 0; m < velicina; m++)
        if (k != m)
          pomocni *=
              (x - temp.at(m).first) / (temp.at(k).first - temp.at(m).first);
      suma += pomocni;
    }

    return suma;
  }
};

// 4. izvedena klasa

class SplineInterpolator : public AbstractInterpolator {
  // atribut klase
  std::vector<double> rezultanti;

public:
  SplineInterpolator(const std::vector<std::pair<double, double>> &data)
      : AbstractInterpolator(data) {
    rezultanti.resize(kordinate.size());
    std::vector<double> alfa(kordinate.size() - 1);
    rezultanti[0] = 0;     // prvi koeficijent
    rezultanti.back() = 0; // zadnji koeficijent
    // racunanje koeficijenata
    for (int i = 1; i < kordinate.size() - 1; i++) {
      alfa[i - 1] = 2 * (kordinate[i + 1].first - kordinate[i - 1].first);
      rezultanti[i] = 3 * ((kordinate[i + 1].second - kordinate[i].second) /
                               (kordinate[i + 1].first - kordinate[i].first) -
                           (kordinate[i].second - kordinate[i - 1].second) /
                               (kordinate[i].first - kordinate[i - 1].first));
    }
    //-------
    for (int i = 1; i < kordinate.size() - 2; i++) {
      double factor =
          (kordinate[i + 1].first - kordinate[i].first) / alfa[i - 1];
      alfa[i] -= factor * (kordinate[i + 1].first - kordinate[i].first);
      rezultanti[i + 1] -= factor * rezultanti[i];
    }
    //-------
    rezultanti[kordinate.size() - 2] /= alfa[kordinate.size() - 3];
    for (int i = kordinate.size() - 3; i >= 1; i--)
      rezultanti[i] =
          (rezultanti[i] -
           (kordinate[i + 1].first - kordinate[i].first) * rezultanti[i + 1]) /
          alfa[i - 1];
  }
  // operatorska funkcija
  double operator()(double x) const override {
    int index = Locate(x);

    if (index != 0)
      index--;
    if (index == kordinate.size() - 1)
      index--;
    // pseudokod racunanje vrijednosti u tacki x SplineInterpolator
    double t = x - kordinate[index].first;
    double delta_x = kordinate[index + 1].first - kordinate[index].first;
    double s = (rezultanti[index + 1] - rezultanti[index]) / (3 * delta_x);
    double q =
        (kordinate[index + 1].second - kordinate[index].second) / delta_x -
        delta_x * (rezultanti[index + 1] + 2 * rezultanti[index]) / 3;
    return kordinate[index].second + t * (q + t * (rezultanti[index] + t * s));
  }
};

// 5.izvedena klasa
class BarycentricInterpolator : public AbstractInterpolator {
  std::vector<double> tezinski;

public:
  BarycentricInterpolator(const std::vector<std::pair<double, double>> &data,
                          int order)
      : AbstractInterpolator(data) {
    if (order > data.size() || order < 0)
      throw std::domain_error("Invalid order");

    tezinski.resize(kordinate.size());
    double pom = 0;
    for (int i = 0; i < kordinate.size(); i++) {
      tezinski[i] = 0;
      for (int z = std::max(1, i + 1 - order);
           z <= std::min(i + 1, static_cast<int>(kordinate.size() - order));
           z++) {
        pom = 1;
        for (int j = z - 1; j < z + order; j++)
          if (j != i)
            pom =
                pom / (kordinate[i].first - kordinate[j].first); // izmjena bila
        if (z % 2 == 0)
          pom = -pom;
      }
      tezinski[i] += pom;
    }
  }

  // operatorska funckija
  double operator()(double x) const override {
    // p i q pomocne varijable
    double p = 0, q = 0;
    for (int i = 0; i < kordinate.size(); i++) {
      if (std::numeric_limits<double>::epsilon() >
          std::fabs(x - kordinate[i].first))
        return kordinate[i].second;
      double u = tezinski[i] / (x - kordinate[i].first);
      p += u * kordinate[i].second;
      q += u;
    }
    return p / q;
  }
  std::vector<double> GetWeights() const { return tezinski; }
};

// 6.izvedena klasa

class TrigonometricInterpolator : public AbstractInterpolator {
public:
  TrigonometricInterpolator(const std::vector<std::pair<double, double>> &data)
      : AbstractInterpolator(data) {
    // provjera periodicnosti
    if (std::numeric_limits<double>::epsilon() >
        std::fabs(kordinate[0].second - kordinate.back().second))
      throw std::domain_error("Function is not periodic");
  }
  double operator()(double x) const override {
    double velicina = kordinate.size() / 2;
    double om =
        2 * std::acos(-1) / (kordinate.back().first - kordinate[0].first);

    double rezultat = 0;

    if (kordinate.size() % 2 == 0) {
      for (int k = 0; k < 2 * velicina + 1; k++) {
        double proizvod = 1;
        for (int j = 0; j < 2 * velicina + 1; j++)
          if (k != j)
            proizvod *=
                std::sin((om / 2) * (x - kordinate[j].first)) /
                std::sin((om / 2) * (kordinate[k].first - kordinate[j].first));
        rezultat += kordinate[k].second * proizvod;
      }
      return rezultat;
    }

    for (int k = 0; k < 2 * velicina; k++) {
      double proizvod = 1;
      for (int j = 0; j < 2 * velicina; j++)
        if (k != j)
          proizvod *=
              std::sin((om / 2) * (x - kordinate[j].first)) /
              std::sin((om / 2) * (kordinate[k].first - kordinate[j].first));
      double alfa = 0;
      for (int j = 0; j < 2 * velicina; j++)
        if (k != j)
          alfa += kordinate[j].first;
      alfa = -alfa;
      rezultat += kordinate[k].second * proizvod *
                  std::sin((om / 2) * (x - alfa)) /
                  std::sin((om / 2) * (kordinate[k].first - alfa));
    }
    return rezultat;
  }
};

int main() {

  try {
    std::vector<std::pair<double, double>> data = {
        {0, 0}, {1, 1}, {2, 4}, {3, 9}, {4, 16}};

    std::cout << "LinearInterpolator testiranje\n";
    LinearInterpolator lin(data);
    std::cout << "lin(2.5) = " << lin(2.5) << "\n\n";

    std::cout << "PolynomialInterpolator testiranje\n";
    PolynomialInterpolator poly(data);
    std::cout << "poly(2.5) = " << poly(2.5) << "\n";

    poly.AddPoint({5, 25});
    std::cout << "poly(3.5) after AddPoint = " << poly(3.5) << "\n";

    auto koeficijenti = poly.GetCoefficients();
    std::cout << "Polynomial coefficients:\n";
    for (double c : koeficijenti)
      std::cout << c << " ";
    std::cout << "\n\n";

    std::cout << "PiecewisePolynomialInterpolator testiranje\n";
    PiecewisePolynomialInterpolator pwi(data, 3);
    std::cout << "pwi(2.5) = " << pwi(2.5) << "\n\n";

    std::cout << "SplineInterpolator testiranje\n";
    SplineInterpolator spline(data);
    std::cout << "spline(2.5) = " << spline(2.5) << "\n\n";

    std::cout << " BarycentricInterpolator testiranje\n";
    BarycentricInterpolator bary(data, 2);
    std::cout << "bary(2.5) = " << bary(2.5) << "\n";

    auto w = bary.GetWeights();
    std::cout << "Weights:\n";
    for (double wi : w)
      std::cout << wi << " ";
    std::cout << "\n\n";

    std::cout << "TrigonometricInterpolator testiranje\n";
    std::vector<std::pair<double, double>> trig_data = {
        {0, 0}, {M_PI / 2, 1}, {M_PI, 0}, {3 * M_PI / 2, -1}, {2 * M_PI, 0}};
    TrigonometricInterpolator trig(trig_data);
    std::cout << "trig(pi/4) = " << trig(M_PI / 4) << "\n\n";

    // izuzeci
    std::cout << "Testiranje izuzetaka\n";
    try {
      PiecewisePolynomialInterpolator bad(data, 1);
    } catch (std::domain_error &e) {
      std::cout << e.what() << "\n";
    }

    try {
      BarycentricInterpolator bad2(data, -1);
    } catch (std::domain_error &e) {
      std::cout << e.what() << "\n";
    }

  } catch (std::exception &e) {
    std::cout << e.what() << "\n";
  }

  return 0;
}

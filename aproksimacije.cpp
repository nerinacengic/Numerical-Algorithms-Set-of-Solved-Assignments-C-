#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

class ChebyshevApproximation {
  int order;
  double a, b;
  std::vector<double> coeff;

  ChebyshevApproximation(const std::vector<double> &c, double xmin, double xmax)
      : order(c.size() - 1), a(xmin), b(xmax), coeff(c) {}

public:
  template <typename Function>
  ChebyshevApproximation(Function f, double xmin, double xmax, int n)
      : order(n), a(xmin), b(xmax), coeff(n + 1) {

    if (xmin >= xmax || n < 1)
      throw std::domain_error("Bad parameters");

    const double PI = std::acos(-1);
    std::vector<double> values(n + 1);

    for (int i = 0; i <= n; i++) {
      double t = std::cos(PI * (2 * i + 1) / (2 * n + 2));
      double x = (xmin + xmax + (xmax - xmin) * t) / 2;
      values[i] = f(x);
    }

    for (int k = 0; k <= n; k++) {
      double sum = 0;
      for (int i = 0; i <= n; i++)
        sum += values[i] * std::cos(PI * k * (2 * i + 1) / (2 * n + 2));
      coeff[k] = 2 * sum / (n + 1);
    }
  }

  void set_m(int m) {
        if (m <= 1 || m > this->order) throw std::domain_error("Bad order");
        this->order = m;
    }

  void trunc(double eps) {
    if (eps < 0)
      throw std::domain_error("Bad tolerance");

    int new_order = 0;
    for (int i = coeff.size() - 1; i >= 0; i--) {
      if (std::fabs(coeff[i]) >= eps) {
        new_order = i;
        break;
      }
    }
    if (new_order < 1)
      throw std::domain_error("Bad tolerance");

    order = new_order;
  }

  double operator()(double x) const {
    if (x < a || x > b)
      throw std::domain_error("Bad argument");

    double t = (2 * x - a - b) / (b - a);

    double Tkm2 = 1;
    double Tkm1 = t;
    double result = coeff[0] / 2 + coeff[1] * t;

    for (int k = 2; k <= order; k++) {
      double Tk = 2 * t * Tkm1 - Tkm2;
      result += coeff[k] * Tk;
      Tkm2 = Tkm1;
      Tkm1 = Tk;
    }
    return result;
  }

  double derivative(double x) const {
    if (x < a || x > b)
      throw std::domain_error("Bad argument");

    double t = (2 * x - a - b) / (b - a);
    double prev = 1;
    double curr = 4 * t;

    double sum = coeff[1] + curr * coeff[2];

    for (int k = 3; k <= order; k++) {
      double next = k * (2 * t * curr / (k - 1) - prev / (k - 2));
      sum += coeff[k] * next;
      prev = curr;
      curr = next;
    }

    return 2 * sum / (b - a);
  }

  ChebyshevApproximation derivative() const {
    double factor = 4 / (b - a);
    std::vector<double> d(order);

    d[order - 1] = factor * order * coeff[order];
    d[order - 2] = factor * (order - 1) * coeff[order - 1];

    for (int k = order - 3; k >= 0; k--)
      d[k] = d[k + 2] + factor * (k + 1) * coeff[k + 1];

    return ChebyshevApproximation(d, a, b);
  }

  ChebyshevApproximation antiderivative() const {
    double factor = 4 / (b - a);
    std::vector<double> integ(order + 2, 0);

    for (int k = 1; k <= order - 1; k++)
      integ[k] = (coeff[k - 1] - coeff[k + 1]) / (factor * k);

    integ[order] = coeff[order - 1] / (factor * order);
    integ[order + 1] = coeff[order] / (factor * (order + 1));

    return ChebyshevApproximation(integ, a, b);
  }

  double integrate(double x1, double x2) const {
    if (x1 < a || x1 > b || x2 < a || x2 > b)
      throw std::domain_error("Bad interval");

    auto F = antiderivative();
    return F(x2) - F(x1);
  }

  double integrate() const {
    double sum = 0;
    for (int k = 1; k <= (order + 1) / 2; k++)
      sum += 2 * coeff[2 * k] / (1 - 4 * k * k);

    sum *= (b - a) / 2;
    sum += coeff[0] * (b - a) / 2;

    return sum;
  }

  void printCoefficients() const {
    for (int i = 0; i <= order; i++)
      std::cout << "c[" << i << "] = " << coeff[i] << std::endl;
  }
};

int main() {
  
	try {
    auto f = [](double x) { return std::sin(x); };

    double xmin = 0;
    double xmax = std::acos(-1);

    ChebyshevApproximation approx(f, xmin, xmax, 20);

    std::cout << approx(std::acos(-1) / 4) << std::endl;
    std::cout << std::sin(std::acos(-1) / 4) << std::endl;

    auto d = approx.derivative();
    std::cout << d(std::acos(-1) / 4) << std::endl;
    std::cout << std::cos(std::acos(-1) / 4) << std::endl;

    std::cout << approx.integrate() << std::endl;
    std::cout << 2 << std::endl;

  } catch (std::exception &e) {
    std::cout << e.what();
  }
}

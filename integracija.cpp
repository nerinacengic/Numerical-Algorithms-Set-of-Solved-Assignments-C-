#include <iostream>
#include <cmath>
#include <limits>
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <functional>
#include <vector>
#include <complex>

template <typename FunType>
bool BracketRoot(FunType f, double x0, double &a, double &b,
                 double hinit = 1e-5, double hmax = 1e10, double lambda = 1.4)
{
    if (hinit <= 0 || hmax <= 0 || lambda <= 0)
        throw std::domain_error("Invalid parameters");

    bool rootBracketed = false;
    double a2 = x0;
    double f1 = f(a2);

    for (int i = 0; i < 2 && !rootBracketed; i++) {
        double h = (i == 0 ? hinit : -hinit);
        a2 = x0;
        f1 = f(a2);

        while (std::fabs(h) < hmax) {
            double b2 = a2 + h;
            double f2 = f(b2);

            if (f1 * f2 <= 0) {
                if (a2 > b2) std::swap(a2, b2);
                a = a2;
                b = b2;
                rootBracketed = true;
                break;
            }

            a2 = b2;
            f1 = f2;
            h *= lambda;
        }
    }

    return rootBracketed;
}


enum RegulaFalsiMode { Unmodified, Illinois, Slavic, IllinoisSlavic };

template <typename FunType>
double RegulaFalsiSolve(FunType f, double a, double b,
                        RegulaFalsiMode mode = Slavic,
                        double eps = 1e-10, int maxiter = 100)
{
    if (f(a) * f(b) > 0)
        throw std::range_error("Root must be bracketed");
    if (eps < 0 || maxiter < 0)
        throw std::domain_error("Invalid parameters");

    auto slavic = [](double x) { return x / (1 + std::abs(x)); };

    double f1, f2, c, c_old;
    int br = 0;

    if (mode == Slavic || mode == IllinoisSlavic) {
        f1 = slavic(f(a));
        f2 = slavic(f(b));
    } else {
        f1 = f(a);
        f2 = f(b);
    }

    c = a;
    c_old = b;

    while (std::abs(c - c_old) > eps) {
        if (br == maxiter)
            throw std::logic_error("Given accuracy has not achieved");

        c_old = c;
        c = (a * f2 - b * f1) / (f2 - f1);

        double f3;
        if (mode == Slavic || mode == IllinoisSlavic)
            f3 = slavic(f(c));
        else
            f3 = f(c);

        if (std::abs(f3) < eps)
            return c;

        if (f1 * f3 < 0) {
            b = a;
            f2 = f1;
        } else {
            if (mode == Illinois || mode == IllinoisSlavic)
                f2 /= 2;
        }

        a = c;
        f1 = f3;
        br++;
    }

    return c;
}


template <typename FunType>
double RiddersSolve(FunType f, double a, double b,
                    double eps = 1e-10, int maxiter = 100)
{
    if (f(a) * f(b) > 0)
        throw std::range_error("Root must be bracketed");
    if (eps < 0 || maxiter < 0)
        throw std::domain_error("Invalid parameters");

    double f1 = f(a);
    double f2 = f(b);
    int br = 0;

    while (std::abs(b - a) > eps) {
        if (br == maxiter)
            throw std::logic_error("Given accuracy has not achieved");

        double c = (a + b) / 2;
        double f3 = f(c);

        if (std::abs(f3) < eps)
            return c;

        int sgn = 0;
        if (f1 > f2)
            sgn = 1;
        else if (f1 < f2)
            sgn = -1;

        double tmp = std::sqrt(f3 * f3 - f1 * f2);
        double d = c + sgn * (f3 * (c - a)) / tmp;
        double f4 = f(d);

        if (std::abs(f4) < eps)
            return d;

        if (f3 * f4 <= 0) {
            a = c;
            b = d;
            f1 = f3;
            f2 = f4;
        } else {
            if (f1 * f4 <= 0) {
                b = d;
                f2 = f4;
            } else {
                a = d;
                f1 = f4;
            }
        }

        br++;
    }

    return (a + b) / 2;
}


template <typename FunType1, typename FunType2>
double NewtonRaphsonSolve(FunType1 f, FunType2 fprim, double x0,
                          double eps = 1e-10, double damping = 0,
                          int maxiter = 100)
{
    if (eps < 0 || maxiter < 0)
        throw std::domain_error("Invalid parameters");

    if (damping < 0 || damping >= 1)
        throw std::domain_error("Invalid parameters");

    double deltaX = std::numeric_limits<double>::infinity();
    double v = f(x0);
    double d = fprim(x0);
    int br = 0;

    while (std::fabs(deltaX) > eps) {
        if (br == maxiter || !std::isfinite(x0) || std::abs(fprim(x0)) < eps)
            throw std::logic_error("Convergence has not achieved");

        if (std::fabs(v) <= eps)
            return x0;

        deltaX = v / d;

        double w = v;
        double x1 = x0 - deltaX;
        v = f(x1);
        d = fprim(x1);

        while (true) {
            if (std::abs(v) <= std::abs(w) && std::isfinite(v) && d != 0)
                break;

            deltaX *= damping;
            if (std::abs(deltaX) < eps)
                throw std::logic_error("Convergence has not achieved");

            x1 = x0 - deltaX;
            v = f(x1);
            d = fprim(x1);
        }

        x0 -= deltaX;
        br++;
    }

    return x0;
}

// zavrsene funkcije 

// == operator za kompleksne brojeve sa tolerancijom
bool operator==(std::complex<double> c1, std::complex<double> c2) {
    if (std::abs(c1.real() - c2.real()) < std::numeric_limits<double>::epsilon()) {
        if (std::abs(c1.imag() - c2.imag()) < std::numeric_limits<double>::epsilon()) {
            return true;
        }
    }
    return false;
}

// množenje kompleksnih brojeva
std::complex<double> operator*(std::complex<double> c1, std::complex<double> c2) {
    return {c1.real() * c2.real() - c1.imag() * c2.imag(),
            c1.real() * c2.imag() + c1.imag() * c2.real()};
}

// množenje realnog broja i kompleksnog
std::complex<double> operator*(double x, std::complex<double> c) {
    std::complex<double> temp(x, 0);
    return temp * c;
}

// Laguerre metoda za kompleksne koeficijente
std::pair<std::complex<double>, bool> Laguerre(std::vector<double> p, int n, std::complex<double> x, double eps, int maxiter) {
    std::complex<double> deltaX = std::numeric_limits<double>::infinity();
    int k = 1;

    while (std::abs(deltaX) > eps && k < maxiter) {
        std::complex<double> f = p[n];
        std::complex<double> d = 0;
        std::complex<double> s = 0;

        for (int i = n - 1; i >= 0; i--) {
            s = s * x + 2.0 * d;
            d = d * x + f;
            f = f * x + p[i];
        }

        if (f == 0) {
            return {x, true};
        }

        std::complex<double> r = std::sqrt((n - 1) * ((n - 1) * d * d - n * f * s));

        if (std::abs(d + r) > std::abs(d - r)) {
            deltaX = n * f / (d + r);
        } else {
            deltaX = n * f / (d - r);
        }

        x = x - deltaX;
        k++;
    }

    if (std::abs(deltaX) <= eps) {
        return {x, true};
    }

    return {x, false};
}

std::pair<std::complex<double>, bool> Laguerre(std::vector<std::complex<double>> p, int n, std::complex<double> x, double eps, int maxiter) {
    std::complex<double> deltaX = std::numeric_limits<double>::infinity();
    int k = 1;

    while (std::abs(deltaX) > eps && k < maxiter) {
        std::complex<double> f = p[n];
        std::complex<double> d = 0;
        std::complex<double> s = 0;

        for (int i = n - 1; i >= 0; i--) {
            s = s * x + 2.0 * d;
            d = d * x + f;
            f = f * x + p[i];
        }

        if (f == 0) {
            return {x, true};
        }

        std::complex<double> r = std::sqrt((n - 1) * ((n - 1) * d * d - n * f * s));

        if (std::abs(d + r) > std::abs(d - r)) {
            deltaX = n * f / (d + r);
        } else {
            deltaX = n * f / (d - r);
        }

        x = x - deltaX;
        k++;
    }

    if (std::abs(deltaX) <= eps) {
        return {x, true};
    }

    return {x, false};
}

// Polinomski korijeni - kompleksni koeficijenti
std::vector<std::complex<double>> PolyRoots(std::vector<std::complex<double>> coefficients, double eps = 1e-10, int maxiters = 100, int maxtrials = 10) {
    if (eps < 0 || maxiters < 0 || maxtrials < 0) {
        throw std::domain_error("Invalid parameters");
    }

    int n = coefficients.size() - 1;
    int i = n;
    int br = n;
    std::vector<std::complex<double>> a;

    while (i >= 1) {
        if (br == maxiters) {
            throw std::logic_error("Convergence has not achieved");
        }

        int t = 1;
        bool var = false;
        std::complex<double> x;

        while (!var && t < maxtrials) {
            x = {0, 0};
            std::pair<std::complex<double>, bool> pair = Laguerre(coefficients, i, x, eps, maxiters);
            var = pair.second;
            x = pair.first;
            t++;
        }

        if (!var) {
            throw std::logic_error("Convergence has not achieved");
        }

        if (std::abs(x.imag()) <= eps) {
            x = x.real();
        }

        a.push_back(x);

        std::complex<double> v = coefficients[i];
        for (int j = i - 1; j >= 0; j--) {
            std::complex<double> w = coefficients[j];
            coefficients[j] = v;
            v = w + x * v;
        }

        i--;
        br++;
    }

    // sortiranje sa običnim if
    std::sort(a.begin(), a.end(), [](std::complex<double> x, std::complex<double> y) {
        if (x.real() < y.real()) {
            return true;
        } else if (x.real() > y.real()) {
            return false;
        } else {
            if (x.imag() < y.imag()) return true;
            return false;
        }
    });

    return a;
}

// Polinomski korijeni - realni koeficijenti
std::vector<std::complex<double>> PolyRoots(std::vector<double> coefficients, double eps = 1e-10, int maxiters = 100, int maxtrials = 10) {
    if (eps < 0 || maxiters < 0 || maxtrials < 0) {
        throw std::domain_error("Invalid parameters");
    }

    int n = coefficients.size() - 1;
    int i = n;
    int it = 0;
    std::vector<std::complex<double>> a(n + 1);

    while (i >= 1) {
        if (it == maxiters) {
            throw std::logic_error("Convergence has not achieved");
        }

        int t = 1;
        bool var = false;
        std::complex<double> x;

        while (!var && t < maxtrials) {
            x = {1, 1};
            std::pair<std::complex<double>, bool> pair = Laguerre(coefficients, i, x, eps, maxiters);
            var = pair.second;
            x = pair.first;
            t++;
        }

        if (!var) {
            throw std::logic_error("Convergence has not achieved");
        }

        if (std::abs(x.imag()) <= eps) {
            x = x.real();
            a[i] = x;
            double v = coefficients[i];

            for (int j = i - 1; j >= 0; j--) {
                double w = coefficients[j];
                coefficients[j] = v;
                v = w + x.real() * v;
            }

            i--;
        } else {
            a[i] = x;
            a[i - 1] = std::conj(x);

            double alfa = 2 * x.real();
            double beta = std::abs(x);
            beta *= beta;

            double u = coefficients[i];
            double v = coefficients[i - 1] + alfa * u;

            for (int j = i - 2; j >= 0; j--) {
                double w = coefficients[j];
                coefficients[j] = u;
                u = v;
                v = w + alfa * v - beta * coefficients[j];
            }

            i -= 2;
        }

        it++;
    }

    a.erase(a.begin());

    
    std::sort(a.begin(), a.end(), [](std::complex<double> c1, std::complex<double> c2) {
        if (std::abs(c1.real() - c2.real()) > std::numeric_limits<double>::epsilon()) {
            if (c1.real() < c2.real()) return true;
            else return false;
        } else {
            if (c1.imag() < c2.imag()) return true;
            else return false;
        }
    });

    return a;
}


double testFunction1(double x) { return x * x - 9; }  

// Funkcija za Newton-Raphson test
double testFunction2(double x) { return std::exp(x) - 2; }  
double testFunction2Prime(double x) { return std::exp(x); }

// Funkcija bez realnih korijena
double testFunction3(double x) { return x * x + 4; } 

// Funkcija sa višestrukim korijenima
double testFunction4(double x) { return (x - 2) * (x - 2) * (x + 1); }  
// Funkcija sa oscilirajućim ponašanjem, izazovna za Newton-Raphson
double testFunction5(double x) { return std::sin(5 * x) / x; }  

int main() {
  
    try {
        double a = 0.0, b = 0.0;
        bool bracketed = BracketRoot(testFunction1, 0.0, a, b);
        if (bracketed == true) {
            std::cout << "BracketRoot: Root bracketed between " << a << " and " << b << std::endl;
        } else {
            std::cout << "BracketRoot: Failed to bracket root" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "BracketRoot error: " << e.what() << std::endl;
    }

   
    try {
        double root = RegulaFalsiSolve(testFunction1, -3, 3);
        std::cout << "Regula Falsi: Root = " << root << ", f(root) = " << testFunction1(root) << std::endl;
    } catch (const std::exception& e) {
        std::cout << "RegulaFalsiSolve error: " << e.what() << std::endl;
    }

   
    try {
        double root = RiddersSolve(testFunction1, -3, 3);
        std::cout << "Ridders method: Root = " << root << ", f(root) = " << testFunction1(root) << std::endl;
    } catch (const std::exception& e) {
        std::cout << "RiddersSolve error: " << e.what() << std::endl;
    }

    
    try {
        double root = NewtonRaphsonSolve(testFunction2, testFunction2Prime, 0.5);
        std::cout << "Newton-Raphson: Root = " << root << ", f(root) = " << testFunction2(root) << std::endl;
    } catch (const std::exception& e) {
        std::cout << "NewtonRaphsonSolve error: " << e.what() << std::endl;
    }

    
    try {
        double root = RegulaFalsiSolve(testFunction3, -2, 2);
        std::cout << "Function3 (no real roots): Root = " << root << ", f(root) = " << testFunction3(root) << std::endl;
    } catch (const std::exception& e) {
        std::cout << "RegulaFalsiSolve error (Function3): " << e.what() << std::endl;
    }

    
    try {
        double root = RiddersSolve(testFunction4, 0, 3);
        std::cout << "Function4 (multiple roots): Root = " << root << ", f(root) = " << testFunction4(root) << std::endl;
    } catch (const std::exception& e) {
        std::cout << "RiddersSolve error (Function4): " << e.what() << std::endl;
    }

    
    try {
        double root = NewtonRaphsonSolve(testFunction5, testFunction2Prime, 0.1);
        std::cout << "Function5 (challenging): Root = " << root << ", f(root) = " << testFunction5(root) << std::endl;
    } catch (const std::exception& e) {
        std::cout << "NewtonRaphsonSolve error (Function5): " << e.what() << std::endl;
    }

    return 0;
}
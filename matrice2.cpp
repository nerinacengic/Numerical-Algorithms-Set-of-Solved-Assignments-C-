#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
#include <algorithm>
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


//-----------------------------------------------------------------------------------------------------------------------------
// zadaca 2 nove implementirane funkcije 
//-----------------------------------------------------------------------------------------------------------------------------

//funkcija za postavljanje vrijednoti elemenata na nulu koji su manji od epsilona 
void Chop(double eps = -1){
  if(eps<0)
    eps=GetEpsilon();
  for( int i=0;i<v.size();i++)
    if(std::fabs(v[i])<eps)
      v[i]=0;

} 
//poredjenje dva vektora po jednakosti sa mogucom razlikom od eps 
bool EqualTo(const Vector &v, double eps = -1) const
{
  if(eps<0)
    eps=GetEpsilon();
  if(v.size()!=this->v.size()) return false;
  for(int i=0;i<v.size();i++)
    if(std::fabs(v[i]- this->v[i])>eps)
      return false;
  return true; 

}

//-----------------------------------KRAJ DODATKA ZADACE 2--------------------------------------------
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
        if(el<0)
          std::cout <<" ";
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

    for (int i = 0; i < redovi; i++)
      for (int j = 0; j < kolone; j++)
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

//-----------------------------------------------------------------------------------------------------------------------
// zadaca 2 dodatno implementirane funkcije Matrix klase 
//----------------------------------------------------------------------------------------------------------------------

//odsjecanje nepotrebnih decimala (zaokruzivanje na nulu)
void Chop(double eps = -1)
{
  if(eps<0)
    eps=GetEpsilon();
  for(int i=0;i<matrica.size();i++)
    for(int j=0;j<matrica[0].size();j++)
      if(std::fabs(matrica[i][j])<eps)
        matrica[i][j]=0;

}
//poredjenje matrica po jednakosti sa razlikom od eps 
bool EqualTo(const Matrix &m, double eps=-1) const {
  if (NCols() != m.NCols() && NRows() != m.NRows())
    return false;
  for (int i = 0; i < NRows(); i++) {
    for (int j = 0; j < NCols(); j++) {
      if (eps < 0 &&
        std::fabs(matrica[i][j] - m.matrica[i][j]) > GetEpsilon() || eps > 0 && std::fabs(matrica[i][j] - m.matrica[i][j]) > eps )
        return false;
    }
  }
  return true;
}

//lijevo matricno dijeljenje 

friend Matrix LeftDiv(Matrix m1, Matrix m2)
{
  if(m1.NRows()!=m1.NCols())
    throw std::domain_error("Divisor matrix is not square");
  if(m1.NRows()!=m2.NRows())
    throw std::domain_error("Incompatible formats");
  int n=m1.NRows();
  int m=m2.NCols();
 for(int k=0;k<n;k++)// popravljena indeksacija 
   {
     int p=k;
      for(int i=k+1;i<n;i++)
        if(std::fabs(m1[i][k])>std::fabs(m1[p][k]))
           p=i;
     if(std::fabs(m1[p][k])<m1.GetEpsilon()) 
       throw std::domain_error("Divisor matrix is singular");
    if(p!=k){
         for(int j=0;j<n;j++)
           std::swap(m1[p][j], m1[k][j]);
         for(int j=0;j<m;j++)
           std::swap(m2[p][j],m2[k][j]);

       }
     for(int i=k+1;i<n;i++)
       {
         double mi=m1[i][k]/m1[k][k];
          for(int j=k;j<n;j++)
            m1[i][j]=m1[i][j]-mi*m1[k][j];
         for(int j=0;j<m;j++)
           m2[i][j]=m2[i][j]-mi*m2[k][j];
       }
   }

  //potrebno je obaviti supstituciju unazad sa popravljenom indeksacijom
  Matrix X(n,m);
  for (int k = 0; k < m; k++) {              
      for (int i = n-1; i >= 0; i--) {          
          double s = m2[i][k];                
          for (int j = i + 1; j < n; j++)  
              s -= m1[i][j] * X[j][k];        
          X[i][k] = s / m1[i][i];            
      }
  }

  return X;
}

//lijevo matricno dijeljenje sa vektorom 
friend Vector LeftDiv(Matrix m, Vector v)
{
  if(m.NRows()!=m.NCols())
    throw std::domain_error("Divisor matrix is not square");
  if(m.NRows()!=v.NElems())
    throw std::domain_error("Incompatible formats");

  int n=m.NRows();

  // pretvaranje vektora u matricu 
  Matrix m2(n,1);
  for(int i=0;i<n;i++)
    m2[i][0]=v[i];
  //pozivanje prethodne funkcije matricnog dijeljenja 
  Matrix X=LeftDiv(m,m2);
  //pretvaranje matrice u vektor 
  Vector vektor(n);
  for(int i=0;i<n;i++)
    vektor[i]=X[i][0];
  return vektor;

}
//dijeljenje matrice skalarom
friend Matrix operator /(const Matrix &m, double s)
{
  if(std::fabs(s)<m.GetEpsilon()) throw std::domain_error("Division by zero");
  Matrix matrica(m.NRows(),m.NCols());
  for(int i=0;i<m.NRows();i++)
    for(int j=0;j<m.NCols();j++)
      matrica[i][j]=m[i][j]/s;
  return matrica;
}
//dijeljenje matrice skalarom sa operatorom dodjele
Matrix &operator /=(double s)
{
  if(std::fabs(s)<GetEpsilon()) throw std::domain_error("Division by zero");
  for(int i=0;i<matrica.size();i++)
    for(int j=0;j<matrica[0].size();j++)
        matrica[i][j]/=s;
  return *this;

}
//desno matricno dijeljenje pokusati popraviti 
friend Matrix operator /(Matrix m1, Matrix m2)
{
  //desno matricno dijeljenje
  m1/=m2;
  return m1;

};
//desno matricno sa operatorom dodjele 
Matrix &operator /=(Matrix m){
  if(m.NRows()!= m.NCols())
    throw std::domain_error("Divisor matrix is not square");
  if(NCols()!=m.NRows())
    throw std::domain_error("Incompatible formats");
  int n=m.NRows();
  int r= NRows();
  Matrix A=m; // matrica sa kojom dijelimo i koja se mijenja 
  Matrix B=*this;// matrica na koju se primjenjuje operator samo radi preglednije petlje 
  for (int k = 0; k < n; k++)
    {
        int p = k;
        for (int j = k + 1; j < n; j++)
            if (std::fabs(A[k][j]) > std::fabs(A[k][p]))
                p = j;

        if (std::fabs(A[k][p]) < A.GetEpsilon())
            throw std::domain_error("Divisor matrix is singular");

        if (p != k)
        {
            for (int i = 0; i < r; i++)
                std::swap(B[i][p], B[i][k]);
            for (int i = 0; i < n; i++)
                std::swap(A[i][p], A[i][k]);
        }

        for (int j = k + 1; j < n; j++)
        {
            double mj = A[k][j] / A[k][k];
            for (int i = 0; i < r; i++)
                B[i][j] -= B[i][k] * mj;
            for (int i = 0; i < n; i++)
                A[i][j] -= A[i][k] * mj;
        }
    }

  //supstitucija unazad u slucaju desnog matricnog dijeljenja
  for (int k = n - 1; k >= 0; k--)
    {
        for (int i = 0; i < r; i++)
            B[i][k] /= A[k][k];

        for (int j = 0; j < k; j++)
        {
            double mj = A[k][j];
            for (int i = 0; i < r; i++)
                B[i][j] -= B[i][k] * mj;
        }
    }

return *this;



}
//determinanta matrice 
double Det() const
{
    if (NRows() != NCols())
        throw std::domain_error("Matrix is not square");

    int n = NRows();
    Matrix temp(*this); 
    double d = 1.0;

    for (int k = 0; k < n; k++)
    {
        int p = k;
        for (int i = k + 1; i < n; i++)
            if (std::fabs(temp.matrica[i][k])>std::fabs(temp.matrica[p][k]))
                p = i;

        if (std::fabs(temp.matrica[p][k]) < temp.GetEpsilon())
            return 0;

        if (p != k)
        {
            for (int j = 0; j < n; j++)
                std::swap(temp.matrica[p][j], temp.matrica[k][j]);
            d = -d;
        }

        d *= temp.matrica[k][k];

        for (int i = k + 1; i < n; i++)
        {
            double mi = temp.matrica[i][k] / temp.matrica[k][k];
            for (int j = k + 1; j < n; j++)
                temp.matrica[i][j] -= mi * temp.matrica[k][j];
        }
    }

    return d;
}

friend double Det(Matrix m)
{
  return m.Det();
};

//inverzna matrica bez dodatnog pravljenja matrice i pivotiranja 

void Invert() {
  if (NRows() != NCols())
    throw std::domain_error("Matrix is not square");
  int n = NRows();
  std::vector<int> vektor(n);
  for (int k = 0; k < n; k++) {
    int p = k;
    for (int i = k + 1; i < n; i++)
      if (std::fabs(matrica[i][k]) > std::fabs(matrica[p][k]))
        p = i;
    if (std::fabs(matrica[p][k]) < GetEpsilon())
      throw std::domain_error("Matrix is singular");
    if (p != k)
      matrica[k].swap(matrica[p]);
    vektor[k] = p;
    double mi = matrica[k][k];
    matrica[k][k] = 1;
    for (int j = 0; j < n; j++)
      matrica[k][j] /= mi;
    for (int i = 0; i < n; i++) {
      if (i != k) {
        mi = matrica[i][k];
        matrica[i][k] = 0;
        for (int j = 0; j < n; j++)
          matrica[i][j] -= mi * matrica[k][j];
      }
    }
  }
  for (int j = n - 1; j >= 0; j--) {
    int p = vektor[j];
    if (p != j)
      for (int i = 0; i < n; i++)
        std::swap(matrica[i][p], matrica[i][j]);
  }
}
//inverzna matrica sa pivotiranjem
friend Matrix Inverse(Matrix m){
  if (m.NRows() != m.NCols())
    throw std::domain_error("Matrix is not square");
  int n = m.NRows();
  std::vector<int> vektor(n);
  for (int k = 0; k < n; k++) {
    int p = k;
    for (int i = k + 1; i < n; i++)
      if (std::fabs(m[i][k]) > std::fabs(m[p][k]))
        p = i;
    if (std::fabs(m[p][k]) < m.GetEpsilon())
      throw std::domain_error("Matrix is singular");
    if (p != k)
      std::swap(m.matrica[k], m.matrica[p]);
    vektor[k] = p;
    double mi = m[k][k];
    m[k][k] = 1;
    for (int j = 0; j < n; j++)
      m[k][j] /= mi;
    for (int i = 0; i < n; i++) {
      if (i != k) {
        mi = m[i][k];
        m[i][k] = 0;
        for (int j = 0; j < n; j++)
          m[i][j] -= mi * m[k][j];
      }
    }
  }
  
  for (int j = n - 1; j >= 0; j--) {
    int p = vektor[j];
    if (p != j)
      for (int i = 0; i < n; i++)
        std::swap(m.matrica[i][p], m.matrica[i][j]);
  }
  return m;
}

//redukcija na RREF formu 
void ReduceToRREF()
{

  int n=NCols();
  int m=NRows();
  int p=0;
  int k=-1;
  int l=-1;
  std::vector<bool>vektor(n,false);

  while(k<m && l<n)
    {
      l=l+1;
      k=k+1;
      double v=0;
      while(v<GetEpsilon() && l<n)
        {
          p=k;
          for(int i=k;i<m;i++)
            if(std::fabs(matrica[i][l])>v)
            {
              v=std::fabs(matrica[i][l]);
              p=i;
            }
          if(v<GetEpsilon())
            l=l+1;
        }
      if(l<n){
        vektor[l]=true;
        if(p!=k)
           std::swap(matrica[p],matrica[k]);
        double mi=matrica[k][l];
        for(int j=l;j<n;j++)
          matrica[k][j]/=mi;
        for(int i=0;i<m;i++)
          if(i!=k)
          {
            mi=matrica[i][l];
            for(int j=l;j<n;j++)
              matrica[i][j]=matrica[i][j]-mi*matrica[k][j];
          }
      }

    }


}
// redukovana forma operatora dodjele
friend Matrix RREF(Matrix m)
{
   m.ReduceToRREF();
  return m;
};

//ispraviti je 
int Rank() const
{
  int rang=0;
  Matrix redukovana=RREF(*this);

  for(int i=0;i<redukovana.NCols();i++)
    {//trazenje nenultih redova
      int suma=0;
      bool provjera=false;
      for(int j=0;j<redukovana.NRows();j++)
        if(std::fabs(redukovana[j][i]-1)>GetEpsilon()&& std::fabs(redukovana[j][i])>GetEpsilon())
        {
          provjera=true;
          break;
        }
      else suma+=redukovana[j][i];
      if(provjera)continue;
      if(suma==1) rang++;
    }

  return rang;

}

friend int Rank(Matrix m)
{
  return m.Rank(); 
}

};


//--------------------------------------KRAJ DODATKA ZADACE 2 ZA KLASU MATRICA-------------------------------------------------




//----------------------------------------ZADACA 2 IMPLEMENTIRANA KLASA LUDECOMPOSER-----------------------------------------
 class LUDecomposer {
    Matrix L, U;
    Vector vektor;
// pomocne funkcije za ovu klasu 
    

public:
LUDecomposer(Matrix m) : L(m.NRows(), m.NCols()), U(m.NRows(), m.NCols()), vektor(m.NRows()) { //pseudokod sa predavanja 
    if (m.NRows() != m.NCols())
        throw std::domain_error("Matrix is not square");
    int n = m.NRows();
    double s = 0;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i <= j; i++) {
            s = m[i][j];
            for (int k = 0; k < i; k++)
                s -= m[i][k] * m[k][j];
            m[i][j] = s;
        }
        int p = j;
        for (int i = j + 1; i < n; i++) {
            s = m[i][j];
            for (int k = 0; k < j; k++)
                s -= m[i][k] * m[k][j];
            m[i][j] = s;
            if (std::fabs(s) > std::fabs(m[p][j]))
                p = i;
        }
        if (std::fabs(m[p][j]) < m.GetEpsilon())
            throw std::domain_error("Matrix is singular");
        if (p != j)
            for (int i = 0; i < n; i++)
                std::swap(m[j][i], m[p][i]); //zamjena
        vektor[j] = p;
        for (int i = j + 1; i < n; i++)
            m[i][j] /= m[j][j];
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i > j)
                L[i][j] = m[i][j];
            else if (i == j) {
                L[i][j] = 1;
                U[i][j] = m[i][j];
            }
            else
                U[i][j] = m[i][j];
        }
    }
}
void SupstitucijaUnaprijedL(Vector b, Vector &y) const;
void SupstitucijaUnazadU(Vector y, Vector &x) const;
//funkcije solve 
   void Solve(const Vector &b, Vector &x) const {
    if (b.NElems() != L.NRows() || b.NElems() != x.NElems())
        throw std::domain_error("Incompatible formats");
    SupstitucijaUnaprijedL(b, x); 
    SupstitucijaUnazadU(x, x);      
}
    Vector Solve(Vector b) const {
    if (b.NElems() != L.NRows())
        throw std::domain_error("Incompatible formats");
    Vector rezultantni(b.NElems());
    SupstitucijaUnaprijedL(b, rezultantni);    
    SupstitucijaUnazadU(rezultantni, rezultantni);    
    return rezultantni;
}
    void Solve(const Matrix &b, Matrix &x) const {
    if (b.NRows() != x.NRows() || b.NCols() != x.NCols())
        throw std::domain_error("Incompatible formats");
    int n = b.NRows();
    int m = b.NCols();
    for (int j = 0; j < m; j++) {
        Vector b_kolone(n);
        for (int i = 0; i < n; i++)
            b_kolone[i] = b[i][j];
        Vector x_kolone(n);
        SupstitucijaUnaprijedL(b_kolone, x_kolone); 
        SupstitucijaUnazadU(x_kolone, x_kolone);    
        for (int i = 0; i < n; i++)
            x[i][j] = x_kolone[i];
    }
}
    Matrix Solve(Matrix b) const {
    if (b.NRows() != b.NCols())
        throw std::domain_error("Incompatible formats");
    int n = b.NRows();
    int m = b.NCols();
    Matrix rezultantni(n, m);
    for (int j = 0; j < m; j++) {
        Vector b_kolone(n);
        for (int i = 0; i < n; i++)
            b_kolone[i] = b[i][j];
        Vector x_kolone(n);
        SupstitucijaUnaprijedL(b_kolone, x_kolone); 
        SupstitucijaUnazadU(x_kolone, x_kolone);    
        for (int i = 0; i < n; i++)
            rezultantni[i][j] = x_kolone[i];
    }
    return rezultantni;
}
    Matrix GetCompactLU() const {
    int n = L.NRows();
    Matrix LUmatrica(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i > j)
                LUmatrica[i][j] = L[i][j];
            else
                LUmatrica[i][j] = U[i][j];
        }
    }
    return LUmatrica;
}
    Matrix GetL() const{return L;};
    Matrix GetU() const{ return U;};
    Vector GetPermuation() const {
    Vector permutacije(vektor.NElems());
    for (int i = 0; i < vektor.NElems(); i++) {
        permutacije[i] = vektor[i] + 1;
    }
    return permutacije;
}
};



void LUDecomposer::SupstitucijaUnaprijedL(Vector b, Vector &y) const {
  int n = b.NElems();
  for (int i = 0; i < n; i++) {
      int p = vektor[i];
      double s = b[p];
      b[p] = b[i];
      for (int j = 0; j < i; j++)
          s -= L[i][j] * y[j];
      y[i] = s;
  }
}
void LUDecomposer::SupstitucijaUnazadU(Vector y, Vector &x) const {
  int n = y.NElems();
  for (int i = n - 1; i >= 0; i--) {
      double s = y[i];
      for (int j = i + 1; j < n; j++)
          s -= U[i][j] * x[j];
      x[i] = s / U[i][i];
      if (std::fabs(x[i]) < x.GetEpsilon())
          x[i] = 0;
  }
}




//--------------------------------------KRAJ DODATKA ZADACE 2 ZA KLASU LUDECOMPOSER----------------------------------------------------


//--------------------------------------ZADACA 2 IMPLEMENTIRANA KLASA QRDECOMPOSER-----------------------------------------------------

  class QRDecomposer {
  Vector dijagonalniElementi;
  Matrix qr;
  public:
//konstruktor 
      QRDecomposer(Matrix m): dijagonalniElementi(m.NRows()), qr(m.NRows(), m.NCols()) {
        //hvatanje izuzetaka
          if(m.NRows() < m.NCols()) throw std::domain_error("Invalid matrix format");
          Matrix w(m.NRows(), m.NCols());
        //pracenje pseudokoda
          for(int k = 0; k < m.NCols(); k++) {
              double s = 0;
              for(int i = k; i < m.NRows(); i++)
                  s += m[i][k] * m[i][k];
              s = std::sqrt(s);
              double mi = std::sqrt(s*(s+std::fabs(m[k][k])));
              if(m[k][k] < 0) s = -s;
              if(mi < m.GetEpsilon()) throw std::domain_error("Matrix is singular");
              w[k][k] = (m[k][k] + s) / mi;
              for(int i = k+1; i < m.NRows(); i++)
                  w[i][k] = m[i][k] / mi; 
              m[k][k] = -s;
              for(int j = k+1; j < m.NCols(); j++) {
                  s = 0;
                  for(int i = k; i < m.NRows(); i++)
                      s += m[i][j] * w[i][k];
                  for(int i = k; i < m.NRows(); i++)
                      m[i][j] -= s * w[i][k];
              }
          }
          for(int i = 0; i < qr.NRows(); i++) {
              for(int j = 0; j < qr.NCols(); j++) {
                  if(j <= i)
                        qr[i][j] = w[i][j];
                  else
                        qr[i][j] = m[i][j];
              }
          }
        //dobivanje dijagonalnih elemenata
          for(int i = 0; i < dijagonalniElementi.NElems(); i++)
                dijagonalniElementi[i] = m[i][i];
      }
      void Solve(const Vector &b, Vector &x) const {
          if(qr.NRows() != qr.NCols()) throw std::domain_error("Matrix is not square");
          if(b.NElems() != qr.NRows()) throw std::domain_error("Incompatible formats");
          if(qr.NCols() != x.NElems()) throw std::domain_error("Incompatible formats");
          
          Vector pomocni = b;
          Vector rezultat = MulQTWith(pomocni);
          for(int k = 0; k < qr.NRows(); k++) {
              for(int i = qr.NCols()-1; i >= 0; i--) {
                  double s = rezultat[i];
                  for(int j = i+1; j < qr.NCols(); j++)
                      s -= qr[i][j] * x[j];
                  x[i] = s / dijagonalniElementi[i];
              }
          }
      }
// pozivanje prethodne za dobivanje rezulzaza 
      Vector Solve(Vector b) const {
          Vector rezultat(b.NElems());
          Solve(b, rezultat);
          return rezultat;
      }
      void Solve(Matrix &b, Matrix &x) const {
          if(qr.NRows() != qr.NCols()) throw std::domain_error("Matrix is not square");
          if(b.NRows() != qr.NRows()) throw std::domain_error("Incompatible formats");
          if(b.NCols() != x.NCols()) throw std::domain_error("Incompatible formats");
          if(x.NRows() != qr.NCols()) throw std::domain_error("Incompatible formats");
          for(int i = 0; i < b.NCols(); i++) {
              Vector b_kolone(b.NRows());
              for(int j = 0; j < b.NRows(); j++)
                  b_kolone[j] = b[j][i];
              Vector x_kolone = Solve(b_kolone);
              for(int j = 0; j < x.NRows(); j++)
                  x[j][i] = x_kolone[j];
          }
      }
//--------------pozivanje prethodne za dobivanje rezultata
      Matrix Solve(Matrix b) const {
          Matrix rezultat(b.NRows(), b.NCols());
          Solve(b, rezultat);
          return rezultat;
      }
// -------------funkcije za mnozenje q i qtransponovano ---------------------------------
      Vector MulQWith(Vector v) const {
          if(v.NElems() != qr.NRows()) throw std::domain_error("Incompatible formats");
          Matrix vektor(qr);
          for(int i = 0; i < vektor.NRows(); i++)
              for(int j = 0; j < vektor.NCols(); j++)
                  if(j > i)
                      vektor[i][j] = vektor[j][i];

          for(int k = vektor.NCols()-1; k >= 0; k--) {
              double s = 0;
              for(int i = k; i < vektor.NRows(); i++)
                  s += vektor[i][k] * v[i];
              for(int i = k; i < vektor.NRows(); i++)
                  v[i] -= s * vektor[i][k];
          }
          return v;
      }
      Matrix MulQWith(Matrix m) const {
          Matrix rez(m);
          for(int i = 0; i < m.NCols(); i++) {
              Vector b_kolone(m.NRows());
              for(int j = 0; j < m.NRows(); j++)
                  b_kolone[j] = m[j][i];
              Vector xCol = MulQWith(b_kolone);
              for(int j = 0; j < rez.NRows(); j++)
                  rez[j][i] = xCol[j];
          }
          return rez;
      }
      Vector MulQTWith(Vector v) const {
          if(v.NElems() != qr.NRows()) throw std::domain_error("Incompatible formats");
          Matrix vektor(qr);
          for(int i = 0; i < vektor.NRows(); i++)
              for(int j = 0; j < vektor.NCols(); j++)
                  if(j > i)
                      vektor[i][j] = vektor[j][i];
          for(int k = 0; k < vektor.NCols(); k++) {
              double s = 0;
              for(int i = k; i < vektor.NRows(); i++)
                  s += vektor[i][k] * v[i];
              for(int i = k; i < vektor.NRows(); i++)
                  v[i] -= s * vektor[i][k];
          }
          return v;
      }
      Matrix MulQTWith(Matrix m) const {
          Matrix rez(m);
          for(int i = 0; i < m.NCols(); i++) {
              Vector b_kolone(m.NRows());
              for(int j = 0; j < m.NRows(); j++)
                  b_kolone[j] = m[j][i];
              Vector x_kolone = MulQTWith(b_kolone);
              for(int j = 0; j < rez.NRows(); j++)
                  rez[j][i] = x_kolone[j];
          }
          return rez;
      }
      Matrix GetQ() const {
          Matrix A(qr);
          Matrix Q(qr.NRows(), qr.NCols());
          for(int i = 0; i < A.NRows(); i++)
              for(int j = 0; j < A.NCols(); j++)
                  if(j > i)
                      A[i][j] = A[j][i];
          for(int j = 0; j < A.NCols(); j++) {
              for(int i = 0; i < A.NRows(); i++)
                  Q[i][j] = 0;
              Q[j][j] = 1;
              for(int k = A.NCols()-1; k >= 0; k--) {
                  double s = 0;
                  for(int i = k; i < A.NRows(); i++)
                      s += A[i][k] * Q[i][j];
                  for(int i = k; i < A.NRows(); i++)
                      Q[i][j] -= s * A[i][k];
              }
          }
          return Q;
      }

//dobivanje matrice R
      Matrix GetR() const { 
          Matrix R(qr.NCols(), qr.NCols());
          for(int i = 0; i < R.NCols(); i++)
              for(int j = i; j < R.NCols(); j++)
                  if(j > i)
                      R[i][j] = qr[i][j];
          for(int i = 0; i < R.NCols(); i++)
              R[i][i] = dijagonalniElementi[i];
          return R; 
      }
  };



// --------------------------------------KRAJ DODATKA ZADACE 2 ZA KLASU QRDECOMPOSER-------------------------------------------------

//------------------implementaicija funkcija za sve klase----------------------------------------------------------------------------

int main(){
// testiranje funkcija svih do sada 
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

     // Testiranje Chop i EqualTo
      Vector v25 = {1e-15, 2.0, -1e-16};
      std::cout << "v6 prije Chop: "; v25.Print(','); std::cout << "\n";
      v6.Chop();
      std::cout << "v6 poslije Chop: "; v25.Print(','); std::cout << "\n";

      


      // --- TEST MATRICA ---
      std::cout << "\n===== TEST MATRICA =====\n";
      Matrix A = {{2, -1, 0},
                  {-1, 2, -1},
                  {0, -1, 2}};
      Matrix B = {{1, 0, 0},
                  {0, 1, 0},
                  {0, 0, 1}};

      std::cout << "Matrica A:\n"; A.Print();
      std::cout << "Matrica B:\n"; B.Print();

      // Sabiranje
      Matrix C = A + B;
      std::cout << "A + B:\n"; C.Print();

      // Množenje
      Matrix D = A * B;
      std::cout << "A * B:\n"; D.Print();

      // Množenje sa skalarom
      Matrix E = 0.5 * A;
      std::cout << "0.5 * A:\n"; E.Print();

      // Lijevo matrično dijeljenje (rješava AX = B)
      std::cout << "\nRješavanje AX = B:\n";
      Matrix X = LeftDiv(A, B);
      std::cout << "X (rješenje):\n"; X.Print();

      // Lijevo matrično dijeljenje sa vektorom
      Vector b = {1, 0, 1};
      Vector x = LeftDiv(A, b);
      std::cout << "x (rješenje sistema A*x=b): "; x.Print(',');

      //desno matricno dijeljenje
     std::cout<<"Desno matricno dijeljenje A/B:\n";
     Matrix F=A/B;
     F.Print(',');


      // Determinanta
      std::cout << "\nDet(A) = " << A.Det() << "\n";

      // Inverzna matrica
      std::cout << "\nA⁻¹:\n";
      Matrix invA = Inverse(A);
      invA.Print();

      // Provjera A * A⁻¹ = I
      std::cout << "\nProvjera A * A⁻¹ ≈ I:\n";
      Matrix ident = A * invA;
      ident.Chop(); // zaokruži male brojeve na nulu
      ident.Print();

      // RREF i Rank
      std::cout << "\nA u RREF formi:\n";
      Matrix rrefA = RREF(A);
      rrefA.Print();

      std::cout << "Rank(A) = " << A.Rank() << "\n";

    std::cout << "\n=== TEST LU DECOMPOSER ===\n";
    Matrix c = {{4, 3}, {6, 3}};
    Vector n = {10, 12};
    LUDecomposer lu(c);
    Vector Y = lu.Solve(n);
    std::cout << "LU solve x:\n"; Y.Print(',');

    Matrix L = lu.GetL();
    Matrix U = lu.GetU();
    std::cout << "L:\n"; PrintMatrix(L);
    std::cout << "U:\n"; PrintMatrix(U);


    //provjere za matrice qr
    std::cout<<" TEST QR DECOMPOSER\n";
    Matrix qr={{1,2,3},{4,5,6},{7,8,9}};
    QRDecomposer qrDecomposer(qr);
    Vector qrVector={1,2,3};
    Vector qrResult=qrDecomposer.Solve(qrVector);
    std::cout<<"Rjesenje qr:\n";
    qrResult.Print(',');


    // hvatanje svih izuzetaka
  } catch (std::exception &e) {
    std::cout << "Exception: " << e.what() << "\n";
  }

    return 0;
}

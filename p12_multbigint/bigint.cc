// Universidad de La Laguna
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y algoritmia
// Curso: 2º
// Práctica 12: Algoritmos Divide y Vencerás (Divide & Conquer)
// Fecha: 10/12/2026
// Autor: Jose Manuel Rodriguez Rodriguez
// Correo: alu0101815671@ull.edu.es
// Compilar: make 

#include "bigint.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <stdexcept>
#include <vector>

Bigint::Bigint(const std::string& s) {
  if (s.empty()) {
    throw std::invalid_argument("Cadena vacía no válida para Bigint");
  }
  digits_.reserve(s.size());
  for (int i = static_cast<int>(s.size()) - 1; i >= 0; --i) {
    if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
      throw std::invalid_argument("Carácter no numérico en Bigint");
    }
    digits_.push_back(static_cast<char>(s[i] - '0'));
  }
  Normalize();
}

Bigint::Bigint(unsigned long long nr) {
  do {
    digits_.push_back(static_cast<char>(nr % 10));
    nr /= 10;
  } while (nr);
}

Bigint::Bigint(const char* s) : Bigint(std::string(s)) {}

void Bigint::Normalize() {
  while (digits_.size() > 1 && digits_.back() == 0) {
    digits_.pop_back();
  }
}

bool Null(const Bigint& a) {
  return a.digits_.size() == 1 && a.digits_[0] == 0;
}

size_t Length(const Bigint& a) {
  return a.digits_.size();
}

int Bigint::operator[](size_t index) const {
  if (digits_.size() <= index) {
    throw std::out_of_range("Índice fuera de rango en Bigint");
  }
  return digits_[index];
}

// Multiplicar por 10^positions insertando ceros (valor 0) al principio de digits_
Bigint Bigint::ShiftLeft10(size_t positions) const {
  if (positions == 0 || Null(*this)) {
    return *this;
  }
  Bigint result;
  result.digits_ = std::string(positions, '\0') + digits_;
  return result;
}

// Dividir en dos partes: low (primeros split_pos dígitos) y high (resto)
void Bigint::Split(size_t split_pos, Bigint* low, Bigint* high) const {
  if (digits_.size() <= split_pos) {
    *low = *this;
    *high = Bigint(0);
    return;
  }
  low->digits_ = digits_.substr(0, split_pos);
  low->Normalize();
  high->digits_ = digits_.substr(split_pos);
  high->Normalize();
}

// Algoritmo Divide y Vencerás de Karatsuba
Bigint Bigint::Karatsuba(const Bigint& x, const Bigint& y, size_t cutoff) {
  size_t n = std::max(Length(x), Length(y));
  if (n <= cutoff) {
    return x * y;
  }

  size_t m = n / 2;
  Bigint x0, x1, y0, y1;
  x.Split(m, &x0, &x1);
  y.Split(m, &y0, &y1);

  Bigint z2 = Karatsuba(x1, y1, cutoff);
  Bigint z0 = Karatsuba(x0, y0, cutoff);
  Bigint z1 = Karatsuba(x1 + x0, y1 + y0, cutoff) - z2 - z0;

  return z2.ShiftLeft10(2 * m) + z1.ShiftLeft10(m) + z0;
}

bool operator==(const Bigint& a, const Bigint& b) {
  return a.digits_ == b.digits_;
}

bool operator!=(const Bigint& a, const Bigint& b) {
  return !(a == b);
}

bool operator<(const Bigint& a, const Bigint& b) {
  size_t n = Length(a);
  size_t m = Length(b);
  if (n != m) {
    return n < m;
  }
  while (n--) {
    if (a.digits_[n] != b.digits_[n]) {
      return a.digits_[n] < b.digits_[n];
    }
  }
  return false;
}

bool operator>(const Bigint& a, const Bigint& b) {
  return b < a;
}

bool operator>=(const Bigint& a, const Bigint& b) {
  return !(a < b);
}

bool operator<=(const Bigint& a, const Bigint& b) {
  return !(a > b);
}

Bigint& Bigint::operator++() {
  size_t i = 0;
  size_t n = digits_.size();
  for (i = 0; i < n && digits_[i] == 9; ++i) {
    digits_[i] = 0;
  }
  if (i == n) {
    digits_.push_back(1);
  } else {
    ++digits_[i];
  }
  return *this;
}

Bigint Bigint::operator++(int) {
  Bigint aux = *this;
  ++(*this);
  return aux;
}

Bigint& Bigint::operator--() {
  if (digits_[0] == 0 && digits_.size() == 1) {
    throw std::underflow_error("Underflow en Bigint");
  }
  size_t i = 0;
  size_t n = digits_.size();
  for (i = 0; i < n && digits_[i] == 0; ++i) {
    digits_[i] = 9;
  }
  --digits_[i];
  Normalize();
  return *this;
}

Bigint Bigint::operator--(int) {
  Bigint aux = *this;
  --(*this);
  return aux;
}

Bigint& operator+=(Bigint& a, const Bigint& b) {
  int t = 0;
  size_t n = Length(a);
  size_t m = Length(b);
  if (m > n) {
    a.digits_.append(m - n, '\0');
  }
  n = Length(a);
  for (size_t i = 0; i < n; ++i) {
    int s = (i < m) ? (a.digits_[i] + b.digits_[i] + t) : (a.digits_[i] + t);
    t = s / 10;
    a.digits_[i] = static_cast<char>(s % 10);
  }
  if (t) {
    a.digits_.push_back(static_cast<char>(t));
  }
  return a;
}

Bigint operator+(const Bigint& a, const Bigint& b) {
  Bigint temp = a;
  temp += b;
  return temp;
}

Bigint& operator-=(Bigint& a, const Bigint& b) {
  if (a < b) {
    throw std::underflow_error("Underflow en resta de Bigint");
  }
  size_t n = Length(a);
  size_t m = Length(b);
  int t = 0;
  for (size_t i = 0; i < n; ++i) {
    int s = (i < m) ? (a.digits_[i] - b.digits_[i] + t) : (a.digits_[i] + t);
    if (s < 0) {
      s += 10;
      t = -1;
    } else {
      t = 0;
    }
    a.digits_[i] = static_cast<char>(s);
  }
  a.Normalize();
  return a;
}

Bigint operator-(const Bigint& a, const Bigint& b) {
  Bigint temp = a;
  temp -= b;
  return temp;
}

Bigint& operator*=(Bigint& a, const Bigint& b) {
  if (Null(a) || Null(b)) {
    a = Bigint();
    return a;
  }
  size_t n = a.digits_.size();
  size_t m = b.digits_.size();
  std::vector<int> v(n + m, 0);

  for (size_t i = 0; i < n; ++i) {
    for (size_t j = 0; j < m; ++j) {
      v[i + j] += a.digits_[i] * b.digits_[j];
    }
  }

  size_t total = n + m;
  a.digits_.resize(v.size());
  int t = 0;
  for (size_t i = 0; i < total; ++i) {
    int s = t + v[i];
    v[i] = s % 10;
    t = s / 10;
    a.digits_[i] = static_cast<char>(v[i]);
  }
  a.Normalize();
  return a;
}

Bigint operator*(const Bigint& a, const Bigint& b) {
  Bigint temp = a;
  temp *= b;
  return temp;
}

Bigint& operator/=(Bigint& a, const Bigint& b) {
  if (Null(b)) {
    throw std::domain_error("División por cero en Bigint");
  }
  if (a < b) {
    a = Bigint();
    return a;
  }
  if (a == b) {
    a = Bigint(1);
    return a;
  }
  int i = static_cast<int>(Length(a)) - 1;
  size_t lgcat = 0;
  std::vector<int> cat(Length(a), 0);
  Bigint t;

  for (; i >= 0 && t * 10 + a.digits_[i] < b; --i) {
    t *= 10;
    t += a.digits_[i];
  }
  for (; i >= 0; --i) {
    t = t * 10 + a.digits_[i];
    int cc = 9;
    while (cc * b > t) {
      --cc;
    }
    t -= cc * b;
    cat[lgcat++] = cc;
  }
  a.digits_.resize(lgcat);
  for (size_t j = 0; j < lgcat; ++j) {
    a.digits_[j] = static_cast<char>(cat[lgcat - j - 1]);
  }
  return a;
}

Bigint operator/(const Bigint& a, const Bigint& b) {
  Bigint temp = a;
  temp /= b;
  return temp;
}

Bigint& operator%=(Bigint& a, const Bigint& b) {
  if (Null(b)) {
    throw std::domain_error("Módulo por cero en Bigint");
  }
  if (a < b) {
    return a;
  }
  if (a == b) {
    a = Bigint();
    return a;
  }
  int i = static_cast<int>(Length(a)) - 1;
  Bigint t;

  for (; i >= 0 && t * 10 + a.digits_[i] < b; --i) {
    t *= 10;
    t += a.digits_[i];
  }
  for (; i >= 0; --i) {
    t = t * 10 + a.digits_[i];
    int cc = 9;
    while (cc * b > t) {
      --cc;
    }
    t -= cc * b;
  }
  a = t;
  return a;
}

Bigint operator%(const Bigint& a, const Bigint& b) {
  Bigint temp = a;
  temp %= b;
  return temp;
}

Bigint& operator^=(Bigint& a, const Bigint& b) {
  Bigint exponent = b;
  Bigint base = a;
  a = 1;
  while (!Null(exponent)) {
    if (exponent[0] & 1) {
      a *= base;
    }
    base *= base;
    DivideBy2(exponent);
  }
  return a;
}

Bigint operator^(const Bigint& a, const Bigint& b) {
  Bigint temp = a;
  temp ^= b;
  return temp;
}

void DivideBy2(Bigint& a) {
  int add = 0;
  for (int i = static_cast<int>(a.digits_.size()) - 1; i >= 0; --i) {
    int digit = (a.digits_[i] >> 1) + add;
    add = ((a.digits_[i] & 1) * 5);
    a.digits_[i] = static_cast<char>(digit);
  }
  a.Normalize();
}

Bigint Sqrt(const Bigint& a) {
  Bigint left(1);
  Bigint right(a);
  Bigint v(1);
  Bigint mid;
  Bigint prod;
  DivideBy2(right);
  while (left <= right) {
    mid += left;
    mid += right;
    DivideBy2(mid);
    prod = (mid * mid);
    if (prod <= a) {
      v = mid;
      ++mid;
      left = mid;
    } else {
      --mid;
      right = mid;
    }
    mid = Bigint();
  }
  return v;
}

// Operador >> corregido inspirándose en el constructor Bigint(const std::string&)
std::istream& operator>>(std::istream& in, Bigint& a) {
  std::string s;
  if (in >> s) {
    a = Bigint(s);
  }
  return in;
}

std::ostream& operator<<(std::ostream& out, const Bigint& a) {
  for (int i = static_cast<int>(a.digits_.size()) - 1; i >= 0; --i) {
    out << static_cast<short>(a.digits_[i]);
  }
  return out;
}
#pragma once

#include <algorithm>
#include <cctype>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class BigInt {
  std::string digits;

 public:
  // Constructors
  BigInt(unsigned long long n = 0);
  BigInt(const std::string&);
  BigInt(const char*);
  BigInt(const BigInt&) = default;

  // Helper Functions
  friend void divide_by_2(BigInt& a);
  friend bool Null(const BigInt&);
  friend int Length(const BigInt&);
  int operator[](const int) const;

  // Karatsuba (Divide & Conquer)
  BigInt ShiftLeft10(size_t positions) const {
    if (positions == 0 || Null(*this)) return *this;
    BigInt res;
    res.digits = std::string(positions, 0) + digits;
    return res;
  }

  void Split(size_t pos, BigInt& low, BigInt& high) const {
    if (digits.size() <= pos) {
      low = *this;
      high = BigInt();
      return;
    }
    low.digits = digits.substr(0, pos);
    while (low.digits.size() > 1 && low.digits.back() == 0) {
      low.digits.pop_back();
    }
    high.digits = digits.substr(pos);
    while (high.digits.size() > 1 && high.digits.back() == 0) {
      high.digits.pop_back();
    }
  }

  static BigInt Karatsuba(const BigInt& x, const BigInt& y, size_t cutoff = 1) {
    size_t n = std::max(Length(x), Length(y));
    if (n <= cutoff) return x * y;

    size_t m = n / 2;
    BigInt x0, x1, y0, y1;
    x.Split(m, x0, x1);
    y.Split(m, y0, y1);

    BigInt z2 = Karatsuba(x1, y1, cutoff);
    BigInt z0 = Karatsuba(x0, y0, cutoff);
    BigInt z1 = Karatsuba(x1 + x0, y1 + y0, cutoff) - z2 - z0;

    return z2.ShiftLeft10(2 * m) + z1.ShiftLeft10(m) + z0;
  }

  // Direct assignment
  BigInt& operator=(const BigInt&) = default;

  // Post/Pre - Incrementation
  BigInt& operator++();
  BigInt operator++(int temp);
  BigInt& operator--();
  BigInt operator--(int temp);

  // Addition and Subtraction
  friend BigInt& operator+=(BigInt&, const BigInt&);
  friend BigInt operator+(const BigInt&, const BigInt&);
  friend BigInt operator-(const BigInt&, const BigInt&);
  friend BigInt& operator-=(BigInt&, const BigInt&);

  // Comparison operators
  friend bool operator==(const BigInt&, const BigInt&);
  friend bool operator!=(const BigInt&, const BigInt&);
  friend bool operator>(const BigInt&, const BigInt&);
  friend bool operator>=(const BigInt&, const BigInt&);
  friend bool operator<(const BigInt&, const BigInt&);
  friend bool operator<=(const BigInt&, const BigInt&);

  // Multiplication and Division
  friend BigInt& operator*=(BigInt&, const BigInt&);
  friend BigInt operator*(const BigInt&, const BigInt&);
  friend BigInt& operator/=(BigInt&, const BigInt&);
  friend BigInt operator/(const BigInt&, const BigInt&);

  // Modulo
  friend BigInt operator%(const BigInt&, const BigInt&);
  friend BigInt& operator%=(BigInt&, const BigInt&);

  // Power Function
  friend BigInt& operator^=(BigInt&, const BigInt&);
  friend BigInt operator^(const BigInt&, const BigInt&);

  // Square Root Function
  friend BigInt sqrt(BigInt& a);

  // Read and Write
  friend std::ostream& operator<<(std::ostream&, const BigInt&);
  friend std::istream& operator>>(std::istream&, BigInt&);

  // Others
  friend BigInt NthCatalan(int n);
  friend BigInt NthFibonacci(int n);
  friend BigInt Factorial(int n);
};

// Alias exigido por el enunciado
using Bigint = BigInt;

inline BigInt::BigInt(const std::string& s) {
  digits = "";
  int n = s.size();
  for (int i = n - 1; i >= 0; i--) {
    if (!std::isdigit(static_cast<unsigned char>(s[i]))) throw("ERROR");
    digits.push_back(s[i] - '0');
  }
}

inline BigInt::BigInt(unsigned long long nr) {
  do {
    digits.push_back(nr % 10);
    nr /= 10;
  } while (nr);
}

inline BigInt::BigInt(const char* s) {
  digits = "";
  for (int i = std::strlen(s) - 1; i >= 0; i--) {
    if (!std::isdigit(static_cast<unsigned char>(s[i]))) throw("ERROR");
    digits.push_back(s[i] - '0');
  }
}

inline bool Null(const BigInt& a) {
  if (a.digits.size() == 1 && a.digits[0] == 0) return true;
  return false;
}

inline int Length(const BigInt& a) {
  return a.digits.size();
}

inline int BigInt::operator[](const int index) const {
  if (static_cast<int>(digits.size()) <= index || index < 0) throw("ERROR");
  return digits[index];
}

inline bool operator==(const BigInt& a, const BigInt& b) {
  return a.digits == b.digits;
}

inline bool operator!=(const BigInt& a, const BigInt& b) {
  return !(a == b);
}

inline bool operator<(const BigInt& a, const BigInt& b) {
  int n = Length(a), m = Length(b);
  if (n != m) return n < m;
  while (n--)
    if (a.digits[n] != b.digits[n]) return a.digits[n] < b.digits[n];
  return false;
}

inline bool operator>(const BigInt& a, const BigInt& b) {
  return b < a;
}

inline bool operator>=(const BigInt& a, const BigInt& b) {
  return !(a < b);
}

inline bool operator<=(const BigInt& a, const BigInt& b) {
  return !(a > b);
}

inline BigInt& BigInt::operator++() {
  int i, n = digits.size();
  for (i = 0; i < n && digits[i] == 9; i++) digits[i] = 0;
  if (i == n)
    digits.push_back(1);
  else
    digits[i]++;
  return *this;
}

inline BigInt BigInt::operator++(int) {
  BigInt aux;
  aux = *this;
  ++(*this);
  return aux;
}

inline BigInt& BigInt::operator--() {
  if (digits[0] == 0 && digits.size() == 1) throw("UNDERFLOW");
  int i, n = digits.size();
  for (i = 0; digits[i] == 0 && i < n; i++) digits[i] = 9;
  digits[i]--;
  if (n > 1 && digits[n - 1] == 0) digits.pop_back();
  return *this;
}

inline BigInt BigInt::operator--(int) {
  BigInt aux;
  aux = *this;
  --(*this);
  return aux;
}

inline BigInt& operator+=(BigInt& a, const BigInt& b) {
  int t = 0, s, i;
  int n = Length(a), m = Length(b);
  if (m > n) a.digits.append(m - n, 0);
  n = Length(a);
  for (i = 0; i < n; i++) {
    if (i < m)
      s = (a.digits[i] + b.digits[i]) + t;
    else
      s = a.digits[i] + t;
    t = s / 10;
    a.digits[i] = (s % 10);
  }
  if (t) a.digits.push_back(t);
  return a;
}

inline BigInt operator+(const BigInt& a, const BigInt& b) {
  BigInt temp;
  temp = a;
  temp += b;
  return temp;
}

inline BigInt& operator-=(BigInt& a, const BigInt& b) {
  if (a < b) throw("UNDERFLOW");
  int n = Length(a), m = Length(b);
  int i, t = 0, s;
  for (i = 0; i < n; i++) {
    if (i < m)
      s = a.digits[i] - b.digits[i] + t;
    else
      s = a.digits[i] + t;
    if (s < 0)
      s += 10, t = -1;
    else
      t = 0;
    a.digits[i] = s;
  }
  while (n > 1 && a.digits[n - 1] == 0) a.digits.pop_back(), n--;
  return a;
}

inline BigInt operator-(const BigInt& a, const BigInt& b) {
  BigInt temp;
  temp = a;
  temp -= b;
  return temp;
}

inline BigInt& operator*=(BigInt& a, const BigInt& b) {
  if (Null(a) || Null(b)) {
    a = BigInt();
    return a;
  }
  int n = a.digits.size(), m = b.digits.size();
  std::vector<int> v(n + m, 0);
  for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++) {
      v[i + j] += (a.digits[i]) * (b.digits[j]);
    }
  n += m;
  a.digits.resize(v.size());
  for (int s, i = 0, t = 0; i < n; i++) {
    s = t + v[i];
    v[i] = s % 10;
    t = s / 10;
    a.digits[i] = v[i];
  }
  for (int i = n - 1; i >= 1 && !v[i]; i--) a.digits.pop_back();
  return a;
}

inline BigInt operator*(const BigInt& a, const BigInt& b) {
  BigInt temp;
  temp = a;
  temp *= b;
  return temp;
}

inline BigInt& operator/=(BigInt& a, const BigInt& b) {
  if (Null(b)) throw("Arithmetic Error: Division By 0");
  if (a < b) {
    a = BigInt();
    return a;
  }
  if (a == b) {
    a = BigInt(1);
    return a;
  }
  int i, lgcat = 0, cc;
  int n = Length(a), m = Length(b);
  std::vector<int> cat(n, 0);
  BigInt t;
  for (i = n - 1; t * 10 + a.digits[i] < b; i--) {
    t *= 10;
    t += a.digits[i];
  }
  for (; i >= 0; i--) {
    t = t * 10 + a.digits[i];
    for (cc = 9; cc * b > t; cc--);
    t -= cc * b;
    cat[lgcat++] = cc;
  }
  a.digits.resize(cat.size());
  for (i = 0; i < lgcat; i++) a.digits[i] = cat[lgcat - i - 1];
  a.digits.resize(lgcat);
  return a;
}

inline BigInt operator/(const BigInt& a, const BigInt& b) {
  BigInt temp;
  temp = a;
  temp /= b;
  return temp;
}

inline BigInt& operator%=(BigInt& a, const BigInt& b) {
  if (Null(b)) throw("Arithmetic Error: Division By 0");
  if (a < b) {
    return a;
  }
  if (a == b) {
    a = BigInt();
    return a;
  }
  int i, lgcat = 0, cc;
  int n = Length(a), m = Length(b);
  std::vector<int> cat(n, 0);
  BigInt t;
  for (i = n - 1; t * 10 + a.digits[i] < b; i--) {
    t *= 10;
    t += a.digits[i];
  }
  for (; i >= 0; i--) {
    t = t * 10 + a.digits[i];
    for (cc = 9; cc * b > t; cc--);
    t -= cc * b;
    cat[lgcat++] = cc;
  }
  a = t;
  return a;
}

inline BigInt operator%(const BigInt& a, const BigInt& b) {
  BigInt temp;
  temp = a;
  temp %= b;
  return temp;
}

inline BigInt& operator^=(BigInt& a, const BigInt& b) {
  BigInt Exponent, Base(a);
  Exponent = b;
  a = 1;
  while (!Null(Exponent)) {
    if (Exponent[0] & 1) a *= Base;
    Base *= Base;
    divide_by_2(Exponent);
  }
  return a;
}

inline BigInt operator^(const BigInt& a, const BigInt& b) {
  BigInt temp(a);
  temp ^= b;
  return temp;
}

inline void divide_by_2(BigInt& a) {
  int add = 0;
  for (int i = a.digits.size() - 1; i >= 0; i--) {
    int digit = (a.digits[i] >> 1) + add;
    add = ((a.digits[i] & 1) * 5);
    a.digits[i] = digit;
  }
  while (a.digits.size() > 1 && !a.digits.back()) a.digits.pop_back();
}

inline BigInt sqrt(BigInt& a) {
  BigInt left(1), right(a), v(1), mid, prod;
  divide_by_2(right);
  while (left <= right) {
    mid += left;
    mid += right;
    divide_by_2(mid);
    prod = (mid * mid);
    if (prod <= a) {
      v = mid;
      ++mid;
      left = mid;
    } else {
      --mid;
      right = mid;
    }
    mid = BigInt();
  }
  return v;
}

inline BigInt NthCatalan(int n) {
  BigInt a(1), b;
  for (int i = 2; i <= n; i++) a *= i;
  b = a;
  for (int i = n + 1; i <= 2 * n; i++) b *= i;
  a *= a;
  a *= (n + 1);
  b /= a;
  return b;
}

inline BigInt NthFibonacci(int n) {
  BigInt a(1), b(1), c;
  if (!n) return c;
  n--;
  while (n--) {
    c = a + b;
    b = a;
    a = c;
  }
  return b;
}

inline BigInt Factorial(int n) {
  BigInt f(1);
  for (int i = 2; i <= n; i++) f *= i;
  return f;
}

inline std::istream& operator>>(std::istream& in, BigInt& a) {
  std::string s;
  if (!(in >> s)) return in;
  a.digits.clear();
  int n = s.size();
  for (int i = n - 1; i >= 0; i--) {
    if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
      throw std::runtime_error("INVALID NUMBER");
    }
    a.digits.push_back(s[i] - '0');
  }
  while (a.digits.size() > 1 && a.digits.back() == 0) {
    a.digits.pop_back();
  }
  return in;
}

inline std::ostream& operator<<(std::ostream& out, const BigInt& a) {
  for (int i = a.digits.size() - 1; i >= 0; i--) {
    out << static_cast<short>(a.digits[i]);
  }
  return out;
}
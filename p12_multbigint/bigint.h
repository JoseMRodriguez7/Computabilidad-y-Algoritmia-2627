// Universidad de La Laguna
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y algoritmia
// Curso: 2º
// Práctica 12: Algoritmos Divide y Vencerás (Divide & Conquer)
// Fecha: 10/12/2026
// Autor: Jose Manuel Rodriguez Rodriguez
// Correo: alu0101815671@ull.edu.es
// Compilar: make 

#ifndef BIGINT_H_
#define BIGINT_H_

#include <cstddef>
#include <iostream>
#include <string>

class Bigint {
 public:
  // Constructores
  Bigint(unsigned long long n = 0);
  explicit Bigint(const std::string& s);
  Bigint(const char* s);
  Bigint(const Bigint& other) = default;
  Bigint& operator=(const Bigint& other) = default;

  // Funciones auxiliares
  friend void DivideBy2(Bigint& a);
  friend bool Null(const Bigint& a);
  friend size_t Length(const Bigint& a);
  int operator[](size_t index) const;

  // Operaciones para Divide y Vencerás (Karatsuba)
  Bigint ShiftLeft10(size_t positions) const;
  void Split(size_t split_pos, Bigint* low, Bigint* high) const;
  static Bigint Karatsuba(const Bigint& x, const Bigint& y, size_t cutoff = 1);

  // Incremento y decremento
  Bigint& operator++();
  Bigint operator++(int);
  Bigint& operator--();
  Bigint operator--(int);

  // Suma y resta
  friend Bigint& operator+=(Bigint& a, const Bigint& b);
  friend Bigint operator+(const Bigint& a, const Bigint& b);
  friend Bigint& operator-=(Bigint& a, const Bigint& b);
  friend Bigint operator-(const Bigint& a, const Bigint& b);

  // Operadores de comparación
  friend bool operator==(const Bigint& a, const Bigint& b);
  friend bool operator!=(const Bigint& a, const Bigint& b);
  friend bool operator>(const Bigint& a, const Bigint& b);
  friend bool operator>=(const Bigint& a, const Bigint& b);
  friend bool operator<(const Bigint& a, const Bigint& b);
  friend bool operator<=(const Bigint& a, const Bigint& b);

  // Multiplicación, división y módulo
  friend Bigint& operator*=(Bigint& a, const Bigint& b);
  friend Bigint operator*(const Bigint& a, const Bigint& b);
  friend Bigint& operator/=(Bigint& a, const Bigint& b);
  friend Bigint operator/(const Bigint& a, const Bigint& b);
  friend Bigint& operator%=(Bigint& a, const Bigint& b);
  friend Bigint operator%(const Bigint& a, const Bigint& b);

  // Potencia y raíz cuadrada
  friend Bigint& operator^=(Bigint& a, const Bigint& b);
  friend Bigint operator^(const Bigint& a, const Bigint& b);
  friend Bigint Sqrt(const Bigint& a);

  // Entrada y salida
  friend std::ostream& operator<<(std::ostream& out, const Bigint& a);
  friend std::istream& operator>>(std::istream& in, Bigint& a);

 private:
  void Normalize();

  // Dígitos almacenados como valores (0-9) del menos al más significativo
  std::string digits_;
};

#endif  // BIGINT_H_
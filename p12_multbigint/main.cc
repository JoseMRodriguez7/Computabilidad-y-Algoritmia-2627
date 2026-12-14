// Universidad de La Laguna
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y algoritmia
// Curso: 2º
// Práctica 12: Algoritmos Divide y Vencerás (Divide & Conquer)
// Fecha: 10/12/2026
// Autor: Jose Manuel Rodriguez Rodriguez
// Correo: alu0101815671@ull.edu.es
// Compilar: make 

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>

#include "bigint.h"

namespace {

Bigint GenerateRandomBigint(size_t num_digits) {
  if (num_digits == 0) {
    return Bigint();  // Sin 0 dentro para evitar ambigüedad con const char*
  }
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> first_digit(1, 9);
  std::uniform_int_distribution<int> other_digits(0, 9);

  std::string s;
  s.reserve(num_digits);
  s.push_back(static_cast<char>('0' + first_digit(gen)));
  for (size_t i = 1; i < num_digits; ++i) {
    s.push_back(static_cast<char>('0' + other_digits(gen)));
  }
  return Bigint(s);
}

void PrintUsage(const char* prog_name) {
  std::cerr << "Uso: " << prog_name
            << " [-k | -m] [-t] [-c <cota>] [-r <digitos>]\n";
}

}  // namespace

int main(int argc, char* argv[]) {
  bool use_karatsuba = true;
  bool show_time = false;
  size_t cutoff = 1;
  bool random_mode = false;
  size_t random_digits = 0;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-k") {
      use_karatsuba = true;
    } else if (arg == "-m") {
      use_karatsuba = false;
    } else if (arg == "-t") {
      show_time = true;
    } else if (arg == "-c") {
      if (i + 1 >= argc) {
        PrintUsage(argv[0]);
        return 1;
      }
      cutoff = std::stoull(argv[++i]);
    } else if (arg == "-r") {
      if (i + 1 >= argc) {
        PrintUsage(argv[0]);
        return 1;
      }
      random_mode = true;
      random_digits = std::stoull(argv[++i]);
    } else {
      PrintUsage(argv[0]);
      return 1;
    }
  }

  Bigint x, y;
  if (random_mode) {
    x = GenerateRandomBigint(random_digits);
    y = GenerateRandomBigint(random_digits);
  } else {
    if (!(std::cin >> x >> y)) {
      std::cerr << "Error leyendo los dos enteros grandes de entrada.\n";
      return 1;
    }
  }

  auto start = std::chrono::high_resolution_clock::now();
  Bigint result = use_karatsuba ? Bigint::Karatsuba(x, y, cutoff) : (x * y);
  auto end = std::chrono::high_resolution_clock::now();

  std::cout << result << '\n';

  if (show_time) {
    std::chrono::duration<double, std::milli> elapsed = end - start;
    std::cout << elapsed.count() << " ms\n";
  }

  return 0;
}
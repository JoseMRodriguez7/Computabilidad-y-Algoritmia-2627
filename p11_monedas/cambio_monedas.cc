// Universidad de La Laguna
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y algoritmia
// Curso: 2º
// Práctica 11: Algoritmos Voraces (Greedy). Cambio de monedas.
// Fecha: 10/12/2026
// Autor: Jose Manuel Rodriguez Rodriguez
// Correo: alu0101815671@ull.edu.es
// Compilar: make 
// cambio_monedas.cc: Uso: ./monedas [-e] [-b] [-o] <cantidad>

#include <iostream>

#include "cambio_monedas.h"

CambioMonedas::CambioMonedas(bool con_billetes) : con_billetes_(con_billetes) {
  if (con_billetes_) {
    // Billetes en céntimos: 500€, 200€, 100€, 50€, 20€, 10€, 5€
    candidatos_ = {50000, 20000, 10000, 5000, 2000, 1000, 500};
  }
  // Monedas en céntimos: 2€, 1€, 50¢, 20¢, 10¢, 5¢, 2¢, 1¢
  std::vector<int> monedas = {200, 100, 50, 20, 10, 5, 2, 1};
  candidatos_.insert(candidatos_.end(), monedas.begin(), monedas.end());
}

std::string CambioMonedas::FormatearUnidad(int centimos) const {
  if (centimos >= 100) {
    return std::to_string(centimos / 100) + "€";
  }
  return std::to_string(centimos) + "¢";
}

std::list<Moneda> CambioMonedas::Voraz(int objetivo_centimos) const {
  std::list<Moneda> solucion;  // S <- Ø
  int suma = 0;                // suma <- 0
  size_t pos = 0;              // Índice de la moneda candidata actual

  while (suma != objetivo_centimos && pos < candidatos_.size()) {
    int v = candidatos_[pos];
    if (suma + v <= objetivo_centimos) {
      // Es factible: añadimos la moneda y NO reiniciamos 'pos'
      if (!solucion.empty() && solucion.back().valor == v) {
        ++solucion.back().cantidad;
      } else {
        solucion.push_back({v, 1});
      }
      suma += v;
    } else {
      // No es factible: pasamos a probar la siguiente moneda más pequeña
      ++pos;
    }
  }

  if (suma != objetivo_centimos) {
    return std::list<Moneda>();  // NO_EXISTE_SOLUCIÓN
  }
  return solucion;
}

std::list<Moneda> CambioMonedas::VorazEficiente(int objetivo_centimos) const {
  std::list<Moneda> solucion;
  int suma = 0;

  for (int valor : candidatos_) {
    int cantidad = (objetivo_centimos - suma) / valor;
    if (cantidad > 0) {
      solucion.push_back({valor, cantidad});
      suma += cantidad * valor;
    }
  }
  return solucion;
}

void CambioMonedas::Mostrar(const std::list<Moneda>& solucion,
                            bool agrupar) const {
  std::cout << "Solución: ";
  int total = 0;
  bool primero = true;

  for (const auto& moneda : solucion) {
    total += moneda.cantidad;
    if (agrupar) {
      if (!primero) std::cout << ", ";
      if (moneda.cantidad > 1) std::cout << moneda.cantidad << "×";
      std::cout << FormatearUnidad(moneda.valor);
      primero = false;
    } else {
      for (int k = 0; k < moneda.cantidad; ++k) {
        if (!primero) std::cout << ", ";
        std::cout << FormatearUnidad(moneda.valor);
        primero = false;
      }
    }
  }

  std::cout << "\n"
            << (con_billetes_ ? "Total billetes o monedas: "
                              : "Total monedas: ")
            << total << "\n";
}

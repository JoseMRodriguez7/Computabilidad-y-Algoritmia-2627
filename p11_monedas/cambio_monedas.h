// Universidad de La Laguna
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y algoritmia
// Curso: 2º
// Práctica 11: Algoritmos Voraces (Greedy). Cambio de monedas.
// Fecha: 10/12/2026
// Autor: Jose Manuel Rodriguez Rodriguez
// Correo: alu0101815671@ull.edu.es
// Compilar: make 

#ifndef CAMBIO_MONEDAS_H_
#define CAMBIO_MONEDAS_H_

#include <list>
#include <string>
#include <vector>

// Representa una denominación seleccionada y su cantidad en el cambio.
struct Moneda {
  int valor;     // Valor en céntimos (ej. 200 para 2€, 50 para 50¢)
  int cantidad;  // Número de unidades de este valor
};

class CambioMonedas {
 public:
  explicit CambioMonedas(bool con_billetes);

  // Algoritmo voraz estándar O(n·m): explora desde la última moneda elegida.
  std::list<Moneda> Voraz(int objetivo_centimos) const;

  // Algoritmo voraz alternativo O(m): calcula unidades por división entera.
  std::list<Moneda> VorazEficiente(int objetivo_centimos) const;

  // Imprime la solución en el formato exigido por la práctica.
  void Mostrar(const std::list<Moneda>& solucion, bool agrupar) const;

 private:
  std::vector<int> candidatos_;
  bool con_billetes_;

  std::string FormatearUnidad(int centimos) const;
};

#endif  // CAMBIO_MONEDAS_H_

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <list>
#include <string>

#include "cambio_monedas.h"

// Convierte "7.43" o "7,43" a céntimos. Devuelve false si el formato es
// inválido.
bool ParsearCantidad(std::string texto, int* centimos) {
  for (char& c : texto) {
    if (c == ',') c = '.';
  }
  char* fin = nullptr;
  double valor = std::strtod(texto.c_str(), &fin);
  if (texto.empty() || *fin != '\0' || valor < 0.0) {
    return false;
  }
  *centimos = static_cast<int>(std::lround(valor * 100.0));
  return true;
}

void MostrarUso(const char* programa) {
  std::cerr << "Uso: " << programa << " [-e] [-b] [-o] <cantidad>\n"
            << "  -e : agrupa la solución contando monedas de cada tipo\n"
            << "  -b : incluye billetes (5€ ... 500€) entre los candidatos\n"
            << "  -o : usa el algoritmo alternativo O(m)\n";
}

int main(int argc, char* argv[]) {
  bool agrupar = false;
  bool billetes = false;
  bool eficiente = false;
  std::string cantidad_str;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-e") {
      agrupar = true;
    } else if (arg == "-b") {
      billetes = true;
    } else if (arg == "-o") {
      eficiente = true;
    } else if (arg == "-h" || arg == "--help") {
      MostrarUso(argv[0]);
      return 0;
    } else if (cantidad_str.empty()) {
      cantidad_str = arg;
    } else {
      MostrarUso(argv[0]);
      return 1;
    }
  }

  int objetivo_centimos = 0;
  if (cantidad_str.empty() ||
      !ParsearCantidad(cantidad_str, &objetivo_centimos)) {
    MostrarUso(argv[0]);
    return 1;
  }

  CambioMonedas cambio(billetes);
  std::list<Moneda> solucion = eficiente
                                   ? cambio.VorazEficiente(objetivo_centimos)
                                   : cambio.Voraz(objetivo_centimos);

  if (solucion.empty() && objetivo_centimos != 0) {
    std::cout << "No existe solución\n";
    return 1;
  }

  cambio.Mostrar(solucion, agrupar);
  return 0;
}
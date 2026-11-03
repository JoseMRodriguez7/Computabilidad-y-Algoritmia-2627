// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 8: Gramática Regular a partir de un DFA
// Autor: José Manuel Rodríguez Rodríguez
// Correo: alu0101815671@ull.edu.es
// Fecha: 02/11/2026
// Archivo grammar.h: Definición de la clase grammar

#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>

/**
 * @struct Production
 * @brief Estructura que representa una regla de producción de la gramática (A -> alfa).
 */
struct Production {
  std::string left_side;  ///< Símbolo no terminal en la parte izquierda de la regla.
  std::string right_side; ///< Secuencia de símbolos en la parte derecha de la regla.
};

/**
 * @class Grammar
 * @brief Clase que representa una Gramática Regular.
 */
class Grammar {
 public:
  /**
   * @brief Constructor de la clase Grammar.
   * @param terminals Conjunto de símbolos terminales (alfabeto).
   * @param non_terminals Conjunto de símbolos no terminales (estados).
   * @param start_symbol Símbolo de arranque de la gramática.
   * @param productions Vector con todas las reglas de producción.
   */
  Grammar(const std::set<std::string>& terminals,
          const std::set<std::string>& non_terminals,
          const std::string& start_symbol,
          const std::vector<Production>& productions);

  /**
   * @brief Vuelca la especificación de la gramática en un fichero de texto plano.
   * @param filename Nombre del fichero con extensión .gra donde se escribirá la gramática.
   */
  void WriteToFile(const std::string& filename, bool alt_format = false) const;

 private:
  std::set<std::string> terminals_;         /// Conjunto de símbolos terminales de la gramática.
  std::set<std::string> non_terminals_;     /// Conjunto de símbolos no terminales (representando los estados).
  std::string start_symbol_;                /// Símbolo inicial por el que comienzan las derivaciones.
  std::vector<Production> productions_;     /// Colección de reglas de producción (P).
};
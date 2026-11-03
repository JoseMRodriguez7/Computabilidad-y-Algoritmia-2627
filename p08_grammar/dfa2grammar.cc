// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 8: Gramática Regular a partir de un DFA
// Autor: José Manuel Rodríguez Rodríguez
// Correo: alu0101815671@ull.edu.es
// Fecha: 02/11/2026
// Archivo dfa2grammar.cc: Programa principal (cliente).

#include <iostream>
#include <string>

#include "automata.h"
#include "grammar.h"

/**
 * @brief Imprime el modo de empleo y la ayuda del programa.
 * Cumple con el requisito de mostrar un texto explicativo cuando se usa --help.
 */
void PrintHelp() {
  std::cout << "Modo de empleo: ./dfa2grammar input.dfa output.gra\n";
  std::cout << "\nDescripción:\n";
  std::cout << "  Este programa lee desde un fichero la especificación de un\n";
  std::cout << "  Autómata Finito Determinista (DFA) y genera automáticamente\n";
  std::cout << "  una gramática regular equivalente que reconoce el mismo lenguaje.\n";
  std::cout << "\nParámetros:\n";
  std::cout << "  input.dfa   Fichero de entrada con la especificación del DFA.\n";
  std::cout << "  output.gra  Fichero de salida donde se guardará la gramática.\n";
}

/**
 * @brief Función principal del programa dfa2grammar.
 * @param argc Número de argumentos pasados por la línea de comandos.
 * @param argv Vector de cadenas con los argumentos.
 * @return int Código de salida (0 si éxito, 1 si error).
 */
int main(int argc, char* argv[]) {
  // Comprobación de la opción de ayuda
  if (argc == 2 && std::string(argv[1]) == "--help") {
    PrintHelp();
    return 0;
  }

  // Verificación del número correcto de parámetros
  if (argc > 4 || argc == 2 || argc == 1) {
    std::cerr << "Modo de empleo: ./dfa2grammar input.dfa output.gra\n";
    std::cerr << "Pruebe './dfa2grammar --help' para más información.\n";
    return 1;
  }

  // Extracción de los nombres de los ficheros
  std::string input_filename{argv[1]};
  std::string output_filename{argv[2]};
  bool alt_format{false};
  if (argc == 4 && std::string(argv[3]) == "alt") {
    alt_format = true;
  }

  // 1. Construir el autómata a partir de la especificación del fichero
  Automata dfa(input_filename);

  // 2. Convertir el DFA a una Gramática Regular
  Grammar regular_grammar = dfa.ConvertToGrammar();

  // 3. Volcar la especificación de la gramática en el fichero de salida
  regular_grammar.WriteToFile(output_filename, alt_format);

  return 0;
}
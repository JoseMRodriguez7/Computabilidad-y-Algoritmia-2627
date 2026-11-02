// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 8: Gramática Regular a partir de un DFA
// Autor: José Manuel Rodríguez Rodríguez
// Correo: alu0101815671@ull.edu.es
// Fecha: 02/11/2026
// Archivo grammar.cc: Implementación de la clase grammar

#include "grammar.h"

Grammar::Grammar(const std::set<std::string>& terminals,
                 const std::set<std::string>& non_terminals,
                 const std::string& start_symbol,
                 const std::vector<Production>& productions)
     : terminals_(terminals),
      non_terminals_(non_terminals),
      start_symbol_(start_symbol),
      productions_(productions) {}

void Grammar::WriteToFile(const std::string& filename) const {
  std::ofstream output_file(filename);
  if (!output_file.is_open()) {
    std::cerr << "Error al crear el archivo de gramática.\n";
    return;
  }

  // 1. Símbolos terminales
  output_file << terminals_.size() << "\n";
  for (const std::string& terminal : terminals_) {
    output_file << terminal << "\n";
  }

  // 2. Símbolos no terminales
  output_file << non_terminals_.size() << "\n";
  for (const std::string& non_terminal : non_terminals_) {
    output_file << non_terminal << "\n";
  }

  // 3. Símbolo de arranque
  output_file << start_symbol_ << "\n";

  // 4. Producciones
  output_file << productions_.size() << "\n";
  for (const auto& production : productions_) {
    output_file << production.left_side << " -> " << production.right_side << "\n";
  }
}
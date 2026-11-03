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

#include <map>
#include <vector>
#include "grammar.h"

Grammar::Grammar(const std::set<std::string>& terminals,
                 const std::set<std::string>& non_terminals,
                 const std::string& start_symbol,
                 const std::vector<Production>& productions)
     : terminals_(terminals),
      non_terminals_(non_terminals),
      start_symbol_(start_symbol),
      productions_(productions) {}

void Grammar::WriteToFile(const std::string& filename, bool alt_format) const {
  std::ofstream output_file(filename);
  if (!output_file.is_open()) {
    std::cerr << "Error al crear el archivo de gramática.\n";
    return;
  }

  // Símbolos terminales
  output_file << terminals_.size() << "\n";
  for (const std::string& terminal : terminals_) {
    output_file << terminal << "\n";
  }

  // Símbolos no terminales
  output_file << non_terminals_.size() << "\n";
  for (const std::string& non_terminal : non_terminals_) {
    output_file << non_terminal << "\n";
  }

  // Símbolo de arranque
  output_file << start_symbol_ << "\n";

  // Producciones
  if (!alt_format) {
    output_file << productions_.size() << "\n";
    for (const auto& production : productions_) {
      output_file << production.left_side << " -> " << production.right_side << "\n";
    }
  } else {
    std::vector<std::string> order; 
    std::map<std::string, std::vector<std::string>> grouped_productions;
    for (const auto& production : productions_) {
      if (grouped_productions.find(production.left_side) == grouped_productions.end()) {
        order.push_back(production.left_side);
      }
      grouped_productions[production.left_side].push_back(production.right_side);
    }
    output_file << order.size() << "\n";
    for (const std::string& left_side : order) {
      output_file << left_side << " -> ";
      const std::vector<std::string>& right_sides = grouped_productions[left_side];
      for (size_t i = 0; i < right_sides.size(); ++i) {
        output_file << right_sides[i];
        if (i < right_sides.size() - 1) output_file << " | ";
      }
      output_file << "\n";
    }
  } 
}
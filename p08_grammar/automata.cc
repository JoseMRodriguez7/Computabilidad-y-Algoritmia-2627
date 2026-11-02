// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 8: Gramática Regular a partir de un DFA
// Autor: José Manuel Rodríguez Rodríguez
// Correo: alu0101815671@ull.edu.es
// Fecha: 02/11/2026
// Archivo automata.cc: Implementacion de la clase Automata.

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <map>

#include "automata.h"
#include "grammar.h"

Automata::Automata(const std::string& filename) {
  std::ifstream input_file(filename);

  if (!input_file.is_open()) {
    std::cerr << "Error al abrir el archivo\n";
    return;
  }
  std::string line;

  /// Ignoramos las lineas de comentarios
  while(std::getline(input_file, line)) {
    if (!line.empty() && line.size() >= 2 && line[0] == '/' && line[1] == '/')
      continue;
    
    if (!line.empty())
      break;
  }

  alphabet_ = Alphabet(line);

  std::getline(input_file, line);
  int states_num{std::stoi(line)};

  std::getline(input_file, line);
  initial_state_ = std::stoi(line);

  while(std::getline(input_file, line)) {
    // Protección por si hay comentarios o líneas vacías entre los estados
    if (line.empty() || (line.size() >= 2 && line[0] == '/' && line[1] == '/')) {
      continue;
    }

    std::stringstream input(line);

    int state_id;
    bool is_acceptance;
    input >> state_id >> is_acceptance;

    State state(state_id, alphabet_, is_acceptance);

    char symbol;
    int destination_id;
    while (input >> symbol >> destination_id) {
      state.AddTransition(Symbol(symbol), destination_id);
    }
    states_.insert({state_id, state});
  }

  if (states_.size() != static_cast<size_t>(states_num)) {
    std::cerr << "Error. El número de estados (" << states_.size()
              << ") no coincide con el especificado (" << states_num
              << ").\n";
    return;
  }

  if (states_.find(initial_state_) == states_.end()) {
    std::cerr << "Error: El estado inicial especificado (" << initial_state_ 
              << ") no existe en el autómata.\n";
    return;
  }

  for (const auto& pair : states_) {
    const State& state(pair.second);
    if (!state.CheckTransitions(states_num)) {
      std::cerr << "Error. El estado " << pair.first
                << " tiene transiciones a estados inexsistentes.\n";
    }
  }
}

void Automata::Simulate(const std::string& filename) {
  std::ifstream input_file(filename);
  std::string chain;

  while (std::getline(input_file, chain)) {
    std::cout << "Est. Actual  Entrada  Nuevo Est.\n";
    int current_id{initial_state_};
    for (char c : chain) {
      State actual_state = states_.at(current_id);

      std::cout << std::setw(6) << current_id 
                << std::setw(11) << c 
                << std::setw(10) << actual_state.Transit(Symbol(c)) << '\n';
      
      current_id = actual_state.Transit(Symbol(c));
      if (current_id == -1)
        break;
    }

    if (current_id != -1 && states_.at(current_id).IsAcceptance()) {
      std::cout << "Cadena de entrada ACEPTADA.\n";
    } else {
      std::cout << "Cadena de entrada RECHAZADA.\n";
    }
  }
}

void Automata::PrintAbsortionStates() const {
  std::vector<int> absortion_states;

  for (const auto& pair : states_) {
    if (pair.second.IsAbsortion())
      absortion_states.push_back(pair.first);
  }

  if (absortion_states.empty()) {
    std::cout << "No se encontraron estados de absorción\n";
  } else {
    std::cout << "Estados de absorción detectados:\n";
    for (size_t i{0}; i < absortion_states.size(); ++i) {
      std::cout << absortion_states[i];
      if (i < absortion_states.size() - 1)
        std::cout << ", ";
    }
    std::cout << std::endl;
  }
}

Grammar Automata::ConvertToGrammar() const {
  std::set<std::string> terminals;
  std::set<std::string> non_terminals;
  std::vector<Production> productions;

  // 1. Símbolos terminales
  for (const Symbol& sym : alphabet_.Getsymbols()) {
    terminals.insert(std::string(1, sym.get_symbol()));
  }

  // 2. Diccionario para traducir ID numérico a Letra Mayúscula
  std::map<int, std::string> id_to_letter;
  char next_letter = 'A';
  
  for (const auto& par_estado : states_) {
    int state_id = par_estado.first;
    
    if (state_id == initial_state_) {
      id_to_letter[state_id] = "S";
    } else {
      if (next_letter == 'S') {
        next_letter++; // Saltamos la 'S' normal para no duplicar el símbolo de arranque
      }
      id_to_letter[state_id] = std::string(1, next_letter);
      next_letter++;
    }
    // Añadimos la letra resultante al conjunto de no terminales
    non_terminals.insert(id_to_letter[state_id]);
  }

  // El símbolo de arranque ahora está garantizado que es "S"
  std::string start_symbol = "S";

  // 3. Recorrer los estados para generar las producciones
  for (const auto& par_estado : states_) {
    const State& current_state = par_estado.second;
    std::string current_non_terminal = id_to_letter[par_estado.first];

    // Producciones normales (q -> ap)
    for (const Symbol& sym : alphabet_.Getsymbols()) {
      int destination = current_state.Transit(sym);
      if (destination != -1) {
        Production new_production;
        new_production.left_side = current_non_terminal;
        // Ahora usamos el diccionario para traducir el ID del estado destino a su letra
        new_production.right_side = std::string(1, sym.get_symbol()) + id_to_letter[destination];
        productions.push_back(new_production);
      }
    }

    // Producción de cadena vacía si es de aceptación (q -> &)
    if (current_state.IsAcceptance()) {
      Production epsilon_production;
      epsilon_production.left_side = current_non_terminal;
      epsilon_production.right_side = "&";
      productions.push_back(epsilon_production);
    }
  }

  return Grammar(terminals, non_terminals, start_symbol, productions);
}
#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
  Lexer lexer;
  Parser parser;
  Program program;

  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    try {
      TokenStream tokens = lexer.tokenize(line);
      if (tokens.empty()) continue;

      const Token* first = tokens.peek();
      if (first->type == TokenType::RUN) {
        program.run();
      } else if (first->type == TokenType::LIST) {
        program.list();
      } else if (first->type == TokenType::CLEAR) {
        program.clear();
      } else if (first->type == TokenType::QUIT) {
        program.clear();
        return 0;
      } else if (first->type == TokenType::HELP) {
        // Print help info if needed, but usually not required for OJ
      } else {
        ParsedLine parsed = parser.parseLine(tokens, line);
        auto lineNum = parsed.getLine();
        Statement* stmt = parsed.fetchStatement();

        if (lineNum.has_value()) {
          if (stmt) {
            program.addStmt(lineNum.value(), stmt);
          } else {
            program.removeStmt(lineNum.value());
          }
        } else {
          if (stmt) {
            try {
              program.execute(stmt);
            } catch (...) {
              delete stmt;
              throw;
            }
            delete stmt;
          }
        }
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << std::endl;
    }
  }
  program.clear();
  return 0;
}
#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

LetStatement::LetStatement(std::string source, std::string varName,
                           Expression* expr)
    : Statement(std::move(source)), varName_(std::move(varName)), expr_(expr) {}

LetStatement::~LetStatement() { delete expr_; }

void LetStatement::execute(VarState& state, Program& program) const {
  state.setValue(varName_, expr_->evaluate(state));
}

PrintStatement::PrintStatement(std::string source, Expression* expr)
    : Statement(std::move(source)), expr_(expr) {}

PrintStatement::~PrintStatement() { delete expr_; }

void PrintStatement::execute(VarState& state, Program& program) const {
  std::cout << expr_->evaluate(state) << std::endl;
}

InputStatement::InputStatement(std::string source, std::string varName)
    : Statement(std::move(source)), varName_(std::move(varName)) {}

void InputStatement::execute(VarState& state, Program& program) const {
  while (true) {
    std::cout << " ? " << std::flush;
    std::string input;
    if (!std::getline(std::cin, input)) {
      break;
    }
    if (input.empty()) continue;
    try {
      size_t pos;
      int val = std::stoi(input, &pos);
      bool only_space = true;
      for (size_t i = pos; i < input.length(); ++i) {
        if (!std::isspace(input[i])) {
          only_space = false;
          break;
        }
      }
      if (!only_space) {
        std::cout << "INVALID NUMBER" << std::endl;
        continue;
      }
      state.setValue(varName_, val);
      break;
    } catch (...) {
      std::cout << "INVALID NUMBER" << std::endl;
      continue;
    }
  }
}

GotoStatement::GotoStatement(std::string source, int targetLine)
    : Statement(std::move(source)), targetLine_(targetLine) {}

void GotoStatement::execute(VarState& state, Program& program) const {
  program.changePC(targetLine_);
}

IfStatement::IfStatement(std::string source, Expression* left, char op,
                         Expression* right, int targetLine)
    : Statement(std::move(source)),
      left_(left),
      right_(right),
      op_(op),
      targetLine_(targetLine) {}

IfStatement::~IfStatement() {
  delete left_;
  delete right_;
}

void IfStatement::execute(VarState& state, Program& program) const {
  int val1 = left_->evaluate(state);
  int val2 = right_->evaluate(state);
  bool condition = false;
  if (op_ == '=')
    condition = (val1 == val2);
  else if (op_ == '>')
    condition = (val1 > val2);
  else if (op_ == '<')
    condition = (val1 < val2);

  if (condition) {
    program.changePC(targetLine_);
  }
}

RemStatement::RemStatement(std::string source) : Statement(std::move(source)) {}

void RemStatement::execute(VarState& state, Program& program) const {}

EndStatement::EndStatement(std::string source) : Statement(std::move(source)) {}

void EndStatement::execute(VarState& state, Program& program) const {
  program.programEnd();
}

IndentStatement::IndentStatement(std::string source)
    : Statement(std::move(source)) {}

void IndentStatement::execute(VarState& state, Program& program) const {
  program.pushScope();
}

DedentStatement::DedentStatement(std::string source)
    : Statement(std::move(source)) {}

void DedentStatement::execute(VarState& state, Program& program) const {
  program.popScope();
}

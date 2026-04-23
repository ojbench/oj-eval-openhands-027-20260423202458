#include "Program.hpp"
#include "Statement.hpp"
#include "utils/Error.hpp"

Program::Program() : programCounter_(-1), programEnd_(false) {}

void Program::addStmt(int line, Statement* stmt) { recorder_.add(line, stmt); }

void Program::removeStmt(int line) { recorder_.remove(line); }

void Program::run() {
  // resetAfterRun(); // Don't clear variables on RUN!
  programEnd_ = false;
  programCounter_ = recorder_.firstLine();
  while (programCounter_ != -1 && !programEnd_) {
    int currentLine = programCounter_;
    const Statement* stmt = recorder_.get(currentLine);
    if (!stmt) {
      break;
    }
    programCounter_ = recorder_.nextLine(currentLine);
    stmt->execute(vars_, *this);
  }
}

void Program::list() const { recorder_.printLines(); }

void Program::clear() {
  recorder_.clear();
  vars_.clear();
}

void Program::execute(Statement* stmt) {
  if (stmt) {
    stmt->execute(vars_, *this);
  }
}

int Program::getPC() const noexcept { return programCounter_; }

void Program::changePC(int line) {
  if (recorder_.hasLine(line)) {
    programCounter_ = line;
  } else {
    throw BasicError("LINE NUMBER ERROR");
  }
}

void Program::programEnd() { programEnd_ = true; }

void Program::pushScope() { vars_.pushScope(); }

void Program::popScope() { vars_.popScope(); }

void Program::resetAfterRun() noexcept {
  vars_.clear();
  programEnd_ = false;
}
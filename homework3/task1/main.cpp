/*
 * я добавил команду avg
 * она выводит среднее баллов с одним знаком после запятой
 * если список пуст возвращает StateError
 */

#include <exception>
#include <iostream>
#include <sstream>
#include <vector>

class LabError : public std::exception {
 private:
  std::string _message;

 public:
  LabError(const std::string& message) : _message{message} {}
  const char* what() const noexcept override { return _message.c_str(); }
};

class ParseError : public LabError {
 public:
  ParseError(const std::string& message) : LabError{message} {}
};

class RangeError : public LabError {
 public:
  RangeError() : LabError{"score out of range"} {}
};

class StateError : public LabError {
 public:
  StateError(const std::string& message) : LabError{message} {}
};

void add(std::vector<std::pair<int, int>>& log, int id, int score);
void undo(std::vector<std::pair<int, int>>& log);
void list(const std::vector<std::pair<int, int>>& log);
void avg(const std::vector<std::pair<int, int>>& log);

bool parseLine(const std::string& line, std::vector<std::pair<int, int>>& log);

int main() {
  std::vector<std::pair<int, int>> log;

  bool running{true};
  while (running) {
    std::string line;
    std::getline(std::cin, line);

    try {
      running = parseLine(line, log);
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}

void add(std::vector<std::pair<int, int>>& log, int id, int score) {
  if (score < 0 || score > 10) {
    throw RangeError{};
  }
  log.push_back({id, score});
}

void undo(std::vector<std::pair<int, int>>& log) {
  if (log.empty()) {
    throw StateError{"nothing to undo"};
  }
  log.pop_back();
}

void list(const std::vector<std::pair<int, int>>& log) {
  if (log.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (const auto& [id, score] : log) {
    std::cout << id << ':' << score << ' ';
  }
  std::cout << '\n';
}

void avg(const std::vector<std::pair<int, int>>& log) {
  if (log.empty()) {
    throw StateError{"nothing to average"};
  }
  long long sum{};
  for (const auto& [id, score] : log) {
    sum += score;
  }

  std::cout << std::fixed;
  std::cout.precision(1);
  std::cout << static_cast<double>(sum) / log.size() << '\n';
}

bool parseLine(const std::string& line, std::vector<std::pair<int, int>>& log) {
  std::stringstream line_in{line};

  std::string command;
  line_in >> command;
  if (command == "add") {
    int id, score;
    if (line_in >> id >> score) {
      add(log, id, score);
    } else {
      throw ParseError{"invalid arguments"};
    }
  } else if (command == "undo") {
    undo(log);
  } else if (command == "list") {
    list(log);
  } else if (command == "stop") {
    return 0;
  } else if (command == "avg") {
    avg(log);
  } else {
    throw ParseError{"unknown command"};
  }
  return 1;
}

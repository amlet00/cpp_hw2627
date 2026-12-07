/*
 * я написал concept Valid с requires:
 * 1) чтобы был operator==
 * 2) чтобы можно было вывести в ostream
 *
 * неподойдет std::vector<int>, т.к. нельзя вывести
 *
 * добавил метод swapParts - возвращает объект с поменяными местами fist и
 * second добавил find course title - найти первую пару с таким second, вывести
 * (title, slot); иначе error
 */

#include <concepts>
#include <iostream>
#include <sstream>
#include <vector>

template <typename T>
concept Valid = requires(const T& a, const T& b, std::ostream& out) {
  { a == b } -> std::same_as<bool>;
  { out << a } -> std::same_as<std::ostream&>;
};

template <Valid T, Valid S>
class Pair {
  friend std::ostream& operator<<(std::ostream& out, const Pair<T, S>& pair) {
    return out << "(" << pair._first << ", " << pair._second << ")";
  }

 private:
  T _first;
  S _second;

 public:
  Pair(const T& first, const S& second) : _first{first}, _second{second} {};
  const T& first() const { return _first; }
  const S& second() const { return _second; }

  Pair<S, T> swapParts() const { return Pair<S, T>{_second, _first}; }

  bool operator==(const Pair<T, S>& other) const {
    return _first == other._first && _second == other._second;
  }
};

bool parseLine(const std::string& line,
               std::vector<Pair<std::string, int>>& log_students,
               std::vector<Pair<int, std::string>>& log_courses);

int main() {
  std::vector<Pair<std::string, int>> log_students;
  std::vector<Pair<int, std::string>> log_courses;

  bool running{true};
  while (running) {
    std::string line;
    std::getline(std::cin, line);

    running = parseLine(line, log_students, log_courses);
  }
}

bool parseLine(const std::string& line,
               std::vector<Pair<std::string, int>>& log_students,
               std::vector<Pair<int, std::string>>& log_courses) {
  std::stringstream line_in{line};

  std::string command;
  line_in >> command;
  if (command == "put") {
    std::string kind;
    line_in >> kind;

    if (kind == "room") {
      std::string name;
      int aud;
      line_in >> name >> aud;
      log_students.push_back({name, aud});
    } else if (kind == "course") {
      int slot;
      std::string title;
      line_in >> slot >> title;
      log_courses.push_back({slot, title});
    }
  } else if (command == "print") {
    std::string kind;
    line_in >> kind;

    if (kind == "room") {
      for (const auto& pair : log_students) {
        std::cout << pair << ' ';
      }
      std::cout << '\n';
    } else if (kind == "course") {
      for (const auto& pair : log_courses) {
        std::cout << pair << ' ';
      }
      std::cout << '\n';
    }
  } else if (command == "find") {
    std::string kind;
    line_in >> kind;

    if (kind == "room") {
      std::string name;
      line_in >> name;

      bool finded{false};
      for (const auto& pair : log_students) {
        if (pair.first() == name) {
          std::cout << pair << '\n';
          finded = true;
          break;
        }
      }
      if (!finded) {
        std::cout << "error\n";
      }
    } else if (kind == "course") {
      std::string title;
      line_in >> title;

      bool finded{false};
      for (const auto& pair : log_courses) {
        if (pair.second() == title) {
          std::cout << pair.swapParts() << '\n';
          finded = true;
          break;
        }
      }
      if (!finded) {
        std::cout << "error\n";
      }
    }
  } else if (command == "eq") {
    std::string kind;
    line_in >> kind;

    if (kind == "room") {
      int i, j;
      line_in >> i >> j;

      if (i < 0 || i >= log_students.size() || j < 0 ||
          j >= log_students.size()) {
        std::cout << "error\n";
        return 1;
      }

      if (log_students[i] == log_students[j]) {
        std::cout << "equal\n";
      } else {
        std::cout << "not equal\n";
      }
    } else if (kind == "course") {
      int i, j;
      line_in >> i >> j;

      if (i < 0 || i >= log_courses.size() || j < 0 ||
          j >= log_courses.size()) {
        std::cout << "error\n";
        return 1;
      }

      if (log_courses[i] == log_courses[j]) {
        std::cout << "equal\n";
      } else {
        std::cout << "not equal\n";
      }
    }
  } else if (command == "quit") {
    return 0;
  } else {
    std::cout << "error\n";
  }
  return 1;
}

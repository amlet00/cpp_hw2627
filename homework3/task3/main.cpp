/*
 * copy-and-swap в Draft& operator=(const Draft& copy);
 * move-and-swap в Draft& operator=(Draft&& moved) noexcept;
 *
 * move a a:
 * сначала перемещаются поля a в temp
 * потом свапаются поля a и temp
 * т.е. a не меняется
 */
#include <iostream>
#include <sstream>
#include <unordered_map>

class Draft {
  friend std::ostream& operator<<(std::ostream& out, const Draft& draft);

 private:
  size_t _size;
  size_t _capacity;
  char* _data;

 public:
  Draft() : _size{}, _capacity{1}, _data{new char[_capacity]} {}
  ~Draft() { delete[] _data; }

  Draft(const Draft& copy);
  Draft(Draft&& moved) noexcept;
  Draft& operator=(const Draft& copy);
  Draft& operator=(Draft&& moved) noexcept;
  void swap(Draft& other) noexcept;

  void append(const std::string& s);

  void clear();
};

bool parseLine(const std::string& line,
               std::unordered_map<std::string, Draft>& drafts);

int main() {
  std::unordered_map<std::string, Draft> drafts;

  bool running{true};
  while (running) {
    std::string line;
    std::getline(std::cin, line);

    running = parseLine(line, drafts);
  }
}

std::ostream& operator<<(std::ostream& out, const Draft& draft) {
  if (draft._size == 0) {
    return out << "(empty)";
  }
  out.write(draft._data, draft._size);
  return out;
}

Draft::Draft(const Draft& copy)
    : _size{copy._size},
      _capacity{copy._capacity},
      _data{new char[copy._capacity]} {
  for (size_t i{}; i < _size; i++) {
    _data[i] = copy._data[i];
  }
}

Draft::Draft(Draft&& moved) noexcept
    : _size{moved._size}, _capacity{moved._capacity}, _data{moved._data} {
  moved._size = 0;
  moved._capacity = 1;
  moved._data = nullptr;
}

Draft& Draft::operator=(const Draft& copy) {
  Draft temp{copy};
  swap(temp);
  return *this;
}

Draft& Draft::operator=(Draft&& moved) noexcept {
  Draft temp{std::move(moved)};
  swap(temp);
  return *this;
}

void Draft::swap(Draft& other) noexcept {
  std::swap(_size, other._size);
  std::swap(_capacity, other._capacity);
  std::swap(_data, other._data);
}

void Draft::append(const std::string& s) {
  size_t n = s.length();
  if (_data == nullptr || n + _size > _capacity) {
    while (_capacity < n + _size) {
      _capacity *= 2;
    }

    char* new_data = new char[_capacity];
    for (size_t i{}; i < _size; i++) {
      new_data[i] = _data[i];
    }
    for (size_t i{}; i < n; i++) {
      new_data[i + _size] = s[i];
    }

    _size += n;
    delete[] _data;
    _data = new_data;
    return;
  }
  for (size_t i{}; i < n; i++) {
    _data[i + _size] = s[i];
  }
  _size += n;
}

void Draft::clear() {
  delete[] _data;
  _size = 0;
  _capacity = 1;
  _data = nullptr;
}

bool parseLine(const std::string& line,
               std::unordered_map<std::string, Draft>& drafts) {
  std::stringstream line_in{line};

  std::string command;
  line_in >> command;
  if (command == "new") {
    std::string name;
    line_in >> name;

    drafts[name] = Draft{};
  } else if (command == "append") {
    std::string name, text;
    line_in >> name >> text;

    drafts[name].append(text);
  } else if (command == "copy") {
    std::string dst, src;
    line_in >> dst >> src;

    drafts[dst] = drafts[src];
  } else if (command == "move") {
    std::string dst, src;
    line_in >> dst >> src;

    drafts[dst] = std::move(drafts[src]);
  } else if (command == "show") {
    std::string name;
    line_in >> name;

    std::cout << drafts[name] << '\n';
  } else if (command == "quit") {
    return 0;
  }
  return 1;
}

/*
 * добавил команду filter_priority k - оставить только заявки с priority >= k
 */
#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;

  Request(int id, int course, int priority)
      : id{id}, course{course}, priority{priority} {};
};

class IsCourse {
 private:
  int _course;

 public:
  IsCourse(int course) : _course{course} {};
  auto operator()(const Request& request) { return request.course == _course; }
};

void applyPredicate(std::function<bool(const Request&)> predicate,
                    std::vector<Request>& requests);
bool parseLine(const std::string& line, std::vector<Request>& requests);

int main() {
  std::vector<Request> requests;

  bool running{true};
  while (running) {
    std::string line;
    std::getline(std::cin, line);

    running = parseLine(line, requests);
  }
}

void applyPredicate(std::function<bool(const Request&)> predicate,
                    std::vector<Request>& requests) {
  std::vector<Request> new_requests;
  for (const auto& request : requests) {
    if (predicate(request)) {
      new_requests.push_back(request);
    }
  }
  requests = new_requests;
}

bool parseLine(const std::string& line, std::vector<Request>& requests) {
  std::stringstream line_in{line};

  std::string command;
  line_in >> command;
  if (command == "add") {
    int id, course, priority;
    line_in >> id >> course >> priority;

    requests.push_back({id, course, priority});
  } else if (command == "print") {
    if (requests.empty()) {
      std::cout << "(empty)\n";
      return 1;
    }
    for (const auto& [id, course, priority] : requests) {
      std::cout << id << ':' << course << ':' << priority << ' ';
    }
    std::cout << '\n';
  } else if (command == "filter_course") {
    int course;
    line_in >> course;

    IsCourse is_course(course);
    applyPredicate(is_course, requests);
  } else if (command == "filter_priority") {
    int priority;
    line_in >> priority;

    applyPredicate(
        [priority](const Request& request) -> bool {
          return request.priority >= priority;
        },
        requests);
  } else if (command == "sort_priority") {
    std::sort(requests.begin(), requests.end(),
              [](const Request& l, const Request& r) {
                return l.priority > r.priority;
              });
  } else if (command == "quit") {
    return 0;
  } else {
    std::cout << "error\n";
  }
  return 1;
}

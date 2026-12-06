/* Введена sort_course — сортировка заявок по возрастанию course.
Реализована лямбдой sort_course и вызывается через std::function*/

#include <algorithm>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>
class Request {
 public:
  int id;
  int course;
  int priority;
};

class PrintAll {
 public:
  void operator()(std::vector<Request>& r) {
    if (r.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (auto& e : r) {
      std::cout << e.id << ':' << e.course << ":" << e.priority << ' ';
    }
    std::cout << '\n';
  }
};

class IsCourse {
  int c;

 public:
  IsCourse(int c) : c(c) {}
  bool operator()(const Request& r) const { return r.course == c; }
};

class FilterCourse {
 public:
  void operator()(std::vector<Request>& r) {
    int k;
    std::cin >> k;
    r.erase(std::stable_partition(r.begin(), r.end(), IsCourse(k)), r.end());
  }
};

int main() {
  std::vector<Request> book;
  auto add{[&book]() {
    Request x;
    std::cin >> x.id >> x.course >> x.priority;
    book.push_back(x);
  }};

  auto sort_priority{[](const Request& a, const Request& b) {
    return a.priority > b.priority;
  }};
  auto sort_course{
      [](const Request& a, const Request& b) { return a.course < b.course; }};

  std::function<void(std::vector<Request>&)> operation;
  std::function<bool(const Request&, const Request&)> comparator;

  std::map<std::string, std::function<void(std::vector<Request>&)>> op = {
      {"filter_course", FilterCourse()}, {"print", PrintAll()}};

  std::map<std::string, std::function<bool(const Request&, const Request&)>>
      cmp = {{"sort_priority", sort_priority}, {"sort_course", sort_course}};

  std::string cmd;
  while (std::cin >> cmd) {
    if (cmd == "quit") {
      return 0;
    }
    if (cmd == "add") {
      add();
    } else if (op.contains(cmd)) {
      operation = op[cmd];
      operation(book);
    } else if (cmp.contains(cmd)) {
      comparator = cmp[cmd];
      std::sort(book.begin(), book.end(), comparator);
    } else {
      std::cout << "error: unknown command\n";
    }
  }
}
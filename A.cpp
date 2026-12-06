// своя команда - best - выводит лучший балл среди всех работ в записной книжке

#include <exception>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

class LabError : public std::exception {
  std::string msg;

 public:
  explicit LabError(std::string m) : msg(std::move(m)) {}
  const char* what() const noexcept override { return msg.c_str(); }
};

class ParseError : public LabError {
 public:
  ParseError() : LabError("unknown command\n") {}
};
class RangeError : public LabError {
 public:
  RangeError() : LabError("out of range\n") {}
};
class StateError : public LabError {
 public:
  StateError() : LabError("logbook is empty\n") {}
};

void add(std::vector<std::vector<int>>& a) {
  int id;
  int score;
  if (!(std::cin >> id >> score)) {
    std::cin.clear();
    std::cin.ignore(1000000, '\n');
    throw ParseError();
  }
  if (score < 0 || score > 10) {
    throw RangeError();
  }
  a.push_back({id, score});
}

void undo(std::vector<std::vector<int>>& a) {
  if (a.empty()) {
    throw StateError();
  }
  a.pop_back();
}

void list(std::vector<std::vector<int>>& a) {
  if (a.empty()) {
    std::cout << "(empty)" << '\n';
    return;
  }
  for (auto e : a) {
    std::cout << e[0] << ':' << e[1] << ' ';
  }
  std::cout << '\n';
}

void best(std::vector<std::vector<int>>& a) {
  if (a.empty()) {
    throw StateError();
  }
  int ans(-1);
  for (auto e : a) {
    if (e[1] > ans) {
      ans = e[1];
    }
  }
  std::cout << ans << '\n';
}

int main() {
  std::map<std::string, void (*)(std::vector<std::vector<int>>&)> commands = {
      {"add", add}, {"undo", undo}, {"list", list}, {"best", best}};
  std::vector<std::vector<int>> logbook;
  std::string cmd;
  while (std::cin >> cmd) {
    if (cmd == "stop") {
      return 0;
    }
    try {
      if (!commands.count(cmd)) {
        throw ParseError();
      }
      commands[cmd](logbook);
    } catch (const LabError& e) {
      std::cout << "error: " << e.what();
    }
  }
}
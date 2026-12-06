/*ограничения на пары: элементы должны иметь перегруженные == и <<, чтобы выполнялись 
требуемые функции. Пример неподходящего типа - vector, map, stack и пр.
Мой метод для пар - swapped - меняет элементы в паре местами и возвращает соответствующий тип данных.
К нему добавлена шаблонная функция swap над вектором пар, которая выводит элементы пары i в обратном порядке.*/


#include <concepts>
#include <exception>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class MyError : public std::exception {
  std::string msg;

 public:
  explicit MyError(std::string m) : msg(std::move(m)) {}
  const char* what() const noexcept override { return msg.c_str(); }
};

class RangeError : public MyError {
 public:
  RangeError() : MyError("error: out of range") {}
};
class NotFoundError : public MyError {
 public:
  NotFoundError() : MyError("error: object not found") {}
};
class UnknownError : public MyError {
 public:
  UnknownError() : MyError("error: unknown command") {}
};

template <typename T>
concept can_do_simple = requires(T x, T y, std::ostream& os) {
  { x == y } -> std::convertible_to<bool>;
  { os << x } -> std::same_as<std::ostream&>;
};

template <can_do_simple T, can_do_simple N>
class Pair {
 public:
  T first;
  N second;
  Pair(T f, N s) : first(f), second(s) {}
  bool operator==(const Pair<T, N>& p) {
    return p.first == first && p.second == second;
  }
  friend std::ostream& operator<<(std::ostream& os, const Pair<T, N>& p) {
    os << '(' << p.first << ", " << p.second << ')';
    return os;
  }
  Pair<N, T> swapped() const { return Pair<N, T>(second, first); }
};

template <can_do_simple T, can_do_simple N>
void put(std::vector<Pair<T, N>>& a) {
  T st;
  N nd;
  std::cin >> st >> nd;
  Pair<T, N> x(st, nd);
  a.push_back(x);
}

template <can_do_simple T, can_do_simple N>
void print(std::vector<Pair<T, N>>& a) {
  for (auto e : a) {
    std::cout << e << ' ';
  }
  std::cout << '\n';
}

template <can_do_simple T, can_do_simple N>
void find(std::vector<Pair<T, N>>& a) {
  T st;
  std::cin >> st;
  for (auto& e : a) {
    if (e.first == st) {
      std::cout << e << '\n';
      return;
    }
  }
  throw NotFoundError();
}

template <can_do_simple T, can_do_simple N>
void eq(std::vector<Pair<T, N>>& a) {
  int i;
  int j;
  std::cin >> i >> j;
  if (i >= a.size() || j >= a.size()) {
    throw RangeError();
  }
  if (a[i] == a[j]) {
    std::cout << "equal\n";
    return;
  }
  std::cout << "not equal\n";
}

template <can_do_simple T, can_do_simple N>
void swap(std::vector<Pair<T, N>>& a) {
  int i;
  std::cin >> i;
  if (i >= a.size()) {
    throw RangeError();
  }
  std::cout << a[i].swapped() << '\n';
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  std::string cmd1;
  std::string cmd2;
  std::vector<std::string> commands = {"put", "print", "find", "eq", "swap"};
  while (std::cin >> cmd1) {
    if (cmd1 == "quit") {
      return 0;
    }
    try {
      bool t = true;
      for (auto& q : commands) {
        if (q == cmd1) {
          t = false;
          continue;
        }
      }
      if (t) {
        throw UnknownError();
      }

      std::cin >> cmd2;
      if (cmd2 != "room" && cmd2 != "course") {
        throw UnknownError();
      }
      if (cmd1 == "put") {
        if (cmd2 == "room") {
          put(room);
        } else {
          put(course);
        }
      } else if (cmd1 == "print") {
        if (cmd2 == "room") {
          print(room);
        } else {
          print(course);
        }
      } else if (cmd1 == "find") {
        if (cmd2 == "room") {
          find(room);
        } else {
          find(course);
        }
      } else if (cmd1 == "eq") {
        if (cmd2 == "room") {
          eq(room);
        } else {
          eq(course);
        }
      } else if (cmd1 == "swap") {
        if (cmd2 == "room") {
          swap(room);
        } else {
          swap(course);
        }
      } else {
        throw UnknownError();
      }
    } catch (const MyError& e) {
      std::cout << e.what() << '\n';
    }
  }
}
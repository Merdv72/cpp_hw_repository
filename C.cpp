/*copy-and-swap реализуется в операторе присваивания с копированием. Создаётся
временный other копирующим конструктором, и с ним объект свапается.
Move-and-swap реализован в операторе присваивания перемещением. Создаётся
временный temp перемещающим конструктором, и с ним объект свапается. Move a a
при такой реализации не меняет а: данные перемещаются в temp, а там свапаются с a, то есть, в итоге никуда не уходят */

#include <iostream>
#include <map>
#include <string>
#include <utility>

class Draft {
  char* data = nullptr;
  size_t size = 0;
  size_t capacity = 0;

 public:
  Draft(size_t cap = 0) : size(0), capacity(cap) { data = new char[capacity]; }

  ~Draft() { delete[] data; }

  Draft(const Draft& copy, size_t cap) : Draft(cap) {
    for (size_t i(0); i < copy.size; ++i) {
      data[i] = copy.data[i];
    }
    size = copy.size;
  }

  Draft(const Draft& copy) : Draft(copy, copy.capacity) {}

  void swap(Draft& other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
  }

  Draft(Draft&& moved) noexcept : Draft(0) { swap(moved); }

  Draft& operator=(const Draft& copy) {
    if (&copy != this) {
      Draft other{copy};
      swap(other);
    }
    return *this;
  }

  Draft& operator=(Draft&& moved) noexcept {
    Draft temp{std::move(moved)};
    swap(temp);
    return *this;
  }

  void append(const char* s) {
    size_t len(0);
    while (s[len] != '\0') {
      ++len;
    }
    if (len + size >= capacity) {
      *this = Draft(*this, 2 * (len + size));
    }
    for (size_t i(0); i < len; ++i) {
      data[i + size] = s[i];
    }
    size += len;
  }
  void append(const std::string& s) {
    if (s.size() + size >= capacity) {
      *this = Draft(*this, 2 * (s.size() + size));
    }
    for (size_t i(0); i < s.size(); ++i) {
      data[i + size] = s[i];
    }
    size += s.size();
  }

  void clear() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
  }

  friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
    if (d.size == 0) {
      os << "(empty)";
    } else {
      for (size_t i(0); i < d.size; ++i) {
        os << d.data[i];
      }
    }
    os << '\n';
    return os;
  }
};

int main() {
  std::map<std::string, Draft> book = {};
  std::string cmd1;
  std::string cmd2;
  while (std::cin >> cmd1) {
    if (cmd1 == "quit") {
      return 0;
    }
    std::cin >> cmd2;
    if (cmd1 == "new") {
      book[cmd2] = Draft(0);
    } else if (cmd1 == "append") {
      std::cin >> cmd1;
      if (book.contains(cmd2)) {
        book[cmd2].append(cmd1);
      }
    } else if (cmd1 == "copy") {
      std::cin >> cmd1;
      if (book.contains(cmd1) && book.contains(cmd2)) {
        book[cmd2] = book[cmd1];
      }
    } else if (cmd1 == "move") {
      std::cin >> cmd1;
      if (book.contains(cmd1) && book.contains(cmd2)) {
        book[cmd2] = std::move(book[cmd1]);
      }
    } else if (cmd1 == "show") {
      if (book.contains(cmd2)) {
        std::cout << book[cmd2];
      }
    }
  }
}
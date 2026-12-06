/*Моделирую PrinterGuard, класс хранит счётчик захваченных объектов. Добавил функцию rename. Вызывается
напрямую от объекта, поэтому не может быть вызывана от незахваченного, как и use, RAII сохраняется.
В main нигде деструктор не вызывается, но проверки после каждого блока говорят, что все ресурсы освобождены.
В аварийном сценарии деструктор вызывается раньше вывода ошибки, потому что released Gojo печатается раньше ошибки*/


#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
  inline static long long counter{0};
  std::string name;

 public:
  static bool IsBusy() { return counter > 0; }
  PrinterGuard(std::string name) : name(name) {
    ++counter;
    std::cout << "acquired " << name << '\n';
  }
  ~PrinterGuard() {
    --counter;
    std::cout << "released " << name << '\n';
  }
  PrinterGuard(const PrinterGuard& p) = delete;
  PrinterGuard& operator=(const PrinterGuard& p) = delete;
  void use() { std::cout << "using " << name << '\n'; }
  void rename(const std::string& s) {
    std::cout << "renamed " << name << " to " << s << '\n';
    name = s;
  }
};

int main() {
  // нормальный
  {
    PrinterGuard printer("Hornet");
    printer.use();
    printer.rename("Knight");
    printer.use();
  }
  std::cout << (PrinterGuard::IsBusy() ? "busy\n" : "free\n");
  // аварийный
  {
    try {
      PrinterGuard printer("Gojo");
      printer.use();
      throw std::runtime_error("error: simulated failure\n");
    } catch (std::runtime_error& e) {
      std::cout << e.what();
    }
  }
  std::cout << (PrinterGuard::IsBusy() ? "busy\n" : "free\n");
}
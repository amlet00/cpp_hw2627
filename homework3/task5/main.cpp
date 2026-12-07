/*
 * реализовал TempFile
 *
 * добавил void rename(const std::string& name) - переименновывает ресурс,
 * если он захвачен
 *
 * 1) нормальный:
 * создал ресурс, использовал, переименовал, использовал, освободил;
 * все выполняется в таком порядке
 *
 * 2) аварийный:
 * создал ресурс, использовал, переименовал, использовал,
 * бросил исключение, но realeased появился раньше сообщения из catch
 */
#include <iostream>
#include <stdexcept>
#include <string>

class TempFile {
 private:
  inline static bool _acquired{false};
  std::string _name;

 public:
  TempFile(const std::string name) : _name(name) {
    _acquired = true;
    std::cout << "acquired " << _name << '\n';
  }
  ~TempFile() {
    _acquired = false;
    std::cout << "released " << _name << '\n';
  }
  TempFile(const TempFile&) = delete;
  TempFile& operator=(const TempFile&) = delete;

  static bool acquired() { return _acquired; }

  void use() const {
    if (_acquired) {
      std::cout << "using " << _name << '\n';
    }
  }

  void rename(const std::string& name) {
    if (_acquired) {
      _name = name;
    }
  }
};

int main() {
  {
    TempFile lab_printer{"lab-printer"};
    lab_printer.use();
    lab_printer.rename("lab_printer");
    lab_printer.use();
  }
  if (!TempFile::acquired()) {
    std::cout << "free\n";
  }

  try {
    {
      TempFile lab_printer{"lab-printer"};
      lab_printer.use();
      lab_printer.rename("lab_printer");
      lab_printer.use();
      throw std::runtime_error{"simulated failure"};
    }
  } catch (const std::runtime_error& e) {
    std::cout << "error: " << e.what() << '\n';
  }

  if (!TempFile::acquired()) {
    std::cout << "free\n";
  }
}

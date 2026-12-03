#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

#include "money.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

using ::lab4::Money;

constexpr int64_t kMaxRubles = 4000000000;
constexpr int64_t kMaxKopeks = 99;
constexpr int64_t kMaxMenuChoice = 7;

bool IsSpace(char symbol) {
  return symbol == ' ' || symbol == '\t' || symbol == '\r' || symbol == '\n';
}

bool IsDigit(char symbol) { return symbol >= '0' && symbol <= '9'; }

bool ReadInt64(const std::string& prompt, int64_t min_value, int64_t max_value,
               int64_t* value) {
  std::cout << prompt << std::flush;
  std::string line;
  if (!std::getline(std::cin, line)) {
    return false;
  }

  size_t pos = 0;
  while (pos < line.size() && IsSpace(line[pos])) {
    ++pos;
  }
  bool negative = false;
  if (pos < line.size() && (line[pos] == '-' || line[pos] == '+')) {
    negative = line[pos] == '-';
    ++pos;
  }

  int64_t parsed = 0;
  int digit_count = 0;
  bool too_long = false;
  while (pos < line.size() && IsDigit(line[pos])) {
    if (digit_count < 18) {
      parsed = parsed * 10 + (line[pos] - '0');
      ++digit_count;
    } else {
      too_long = true;
    }
    ++pos;
  }
  while (pos < line.size() && IsSpace(line[pos])) {
    ++pos;
  }

  if (digit_count == 0 || pos != line.size()) {
    std::cout << "  Ошибка: нужно ввести целое число.\n";
    return false;
  }
  if (negative) {
    parsed = -parsed;
  }
  if (too_long || parsed < min_value || parsed > max_value) {
    std::cout << "  Ошибка: значение должно быть в диапазоне [" << min_value
              << "; " << max_value << "].\n";
    return false;
  }
  *value = parsed;
  return true;
}

bool ReadMoney(const std::string & title, Money * money) {
      std::cout << '\n' << title << '\n';
      int64_t rubles = 0;
      while (!ReadInt64("  Рубли [0..4000000000]: ", 0, kMaxRubles, &rubles)) {
          if (std::cin.eof()) {
              return false;
          }
      }
      int64_t kopeks = 0;
      while (!ReadInt64("  Копейки [0..99]: ", 0, kMaxKopeks, &kopeks)) {
          if (std::cin.eof()) {
              return false;
          }
      }
      *money =
          Money(static_cast<unsigned int>(rubles), static_cast<short>(kopeks));
      return true;
  }

bool ReadKopeksCount(unsigned int* kopeks) {
  int64_t value = 0;
  while (!ReadInt64("  Количество копеек [0..4000000000]: ", 0, kMaxRubles,
                    &value)) {
    if (std::cin.eof()) {
      return false;
    }
  }
  *kopeks = static_cast<unsigned int>(value);
  return true;
}

void PrintMenu() {
  std::cout << "\n=== Лабораторная работа 4, вариант 13: класс Money ===\n"
            << "  1. Ввести сумму и вывести её на экран\n"
            << "  2. Показать конструкторы и свойства\n"
            << "  3. Задание 1: вычесть копейки из суммы\n"
            << "  4. Задание 2: ++ и -- (одна копейка)\n"
            << "  5. Задание 2: приведения к unsigned int и bool\n"
            << "  6. Задание 2: вычесть копейки оператором '-'\n"
            << "  7. Задание 2: вычесть другую сумму\n"
            << "  0. Выход\n";
}

void PrintSum(const std::string& title, const Money& money) {
  std::cout << "  " << title << ": " << money << "\n";
}

void RunEnterSum(Money* current) {
  if (!ReadMoney("Введите сумму:", current)) {
    return;
  }
  PrintSum("Введённая сумма", *current);
}

void RunConstructorDemo() {
  const Money zero;
  PrintSum("Money()", zero);

  int64_t rubles = 0;
  if (!ReadInt64("  Рубли для Money(рубли): ", 0, kMaxRubles, &rubles)) {
    return;
  }
  const Money rubles_only(static_cast<unsigned int>(rubles));
  PrintSum("Money(рубли)", rubles_only);

  Money full;
  if (!ReadMoney("Введите рубли и копейки для Money(рубли, копейки):",
                 &full)) {
    return;
  }
  PrintSum("Money(рубли, копейки)", full);
  PrintSum("Копия", Money(full));

  Money changed;
  changed.SetRubles(full.Rubles());
  changed.SetKopeks(30);
  PrintSum("После SetKopeks(30)", changed);
}

void RunSubtractKopeks(const Money& current) {
  unsigned int kopeks = 0;
  if (!ReadKopeksCount(&kopeks)) {
    return;
  }
  PrintSum("Сумма до вычитания", current);
  std::cout << "  Вычитаемые копейки: " << kopeks << "\n";
  PrintSum("Сумма после вычитания", current.SubtractKopeks(kopeks));
}

void RunUnaryOperators(const Money& current) {
  Money sum = current;
  PrintSum("Сумма до операции", sum);
  ++sum;
  PrintSum("После ++sum", sum);
  --sum;
  PrintSum("После --sum", sum);

  Money zero;
  --zero;
  PrintSum("-- для нулевой суммы", zero);
}

void RunConversions(const Money& current) {
  PrintSum("Сумма", current);
  std::cout << "  unsigned int (явно, только рубли): "
            << static_cast<unsigned int>(current) << "\n";
  const bool is_not_zero = current;
  std::cout << "  bool (неявно, сумма не равна нулю): "
            << (is_not_zero ? "true" : "false") << "\n";
}

void RunSubtractKopeksOperator(const Money& current) {
  unsigned int kopeks = 0;
  if (!ReadKopeksCount(&kopeks)) {
    return;
  }
  PrintSum("Сумма до вычитания", current);
  std::cout << "  Вычитаемые копейки: " << kopeks << "\n";
  PrintSum("Сумма после вычитания", current - kopeks);
}

void RunSubtractMoney(const Money& current) {
  Money subtrahend;
  if (!ReadMoney("Введите вычитаемую сумму:", &subtrahend)) {
    return;
  }
  PrintSum("Сумма до вычитания", current);
  PrintSum("Вычитаемая сумма", subtrahend);
  PrintSum("Сумма после вычитания", current - subtrahend);
}

} 

int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
#endif

  Money current;
  bool running = true;
  while (running) {
    PrintMenu();
    int64_t choice = 0;
    if (!ReadInt64("Ваш выбор: ", 0, kMaxMenuChoice, &choice)) {
      running = !std::cin.eof();
      continue;
    }
    switch (choice) {
      case 0:
        running = false;
        break;
      case 1:
        RunEnterSum(&current);
        running = !std::cin.eof();
        break;
      case 2:
        RunConstructorDemo();
        running = !std::cin.eof();
        break;
      case 3:
        RunSubtractKopeks(current);
        running = !std::cin.eof();
        break;
      case 4:
        RunUnaryOperators(current);
        break;
      case 5:
        RunConversions(current);
        break;
      case 6:
        RunSubtractKopeksOperator(current);
        running = !std::cin.eof();
        break;
      case 7:
        RunSubtractMoney(current);
        running = !std::cin.eof();
        break;
      default:
        std::cout << "  Ошибка: неизвестное действие.\n";
        break;
    }
  }
  std::cout << "\nРабота программы завершена.\n";
  return 0;
}

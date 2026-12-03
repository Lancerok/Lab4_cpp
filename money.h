#ifndef LAB4_MONEY_H_
#define LAB4_MONEY_H_

#include <cstdint>
#include <ostream>

namespace lab4 {

class Money {
 public:
  static constexpr short kKopeksPerRuble = 100;

  Money();
  explicit Money(unsigned int rubles);
  Money(unsigned int rubles, short kopeks);
  Money(const Money& other) = default;

  Money& operator=(const Money& other) = default;

  unsigned int Rubles() const { return rubles_; }
  short Kopeks() const { return kopeks_; }

  void SetRubles(unsigned int rubles);
  void SetKopeks(short kopeks);

  Money SubtractKopeks(unsigned int kopeks) const;

  Money& operator++();
  Money& operator--();

  explicit operator unsigned int() const { return rubles_; }
  operator bool() const { return rubles_ != 0 || kopeks_ != 0; }

  Money operator-(unsigned int kopeks) const;
  Money operator-(const Money& other) const;

 private:
  int64_t TotalKopeks() const;
  void SetTotalKopeks(int64_t total_kopeks);
  void Normalize();

  unsigned int rubles_;
  short kopeks_;
};

std::ostream& operator<<(std::ostream& os, const Money& money);

}  

#endif 

#include "money.h"

#include <cstdint>
#include <limits>
#include <ostream>

namespace lab4 {
namespace {

constexpr int64_t kMaxTotalKopeks =
    static_cast<int64_t>(std::numeric_limits<unsigned int>::max()) *
        Money::kKopeksPerRuble +
    (Money::kKopeksPerRuble - 1);

}  

Money::Money() : rubles_(0), kopeks_(0) {}

Money::Money(unsigned int rubles) : rubles_(rubles), kopeks_(0) {}

Money::Money(unsigned int rubles, short kopeks)
    : rubles_(rubles), kopeks_(kopeks) {
  Normalize();
}

void Money::SetRubles(unsigned int rubles) { rubles_ = rubles; }

void Money::SetKopeks(short kopeks) {
  kopeks_ = kopeks;
  Normalize();
}

Money Money::SubtractKopeks(unsigned int kopeks) const {
  Money result(*this);
  result.SetTotalKopeks(TotalKopeks() - static_cast<int64_t>(kopeks));
  return result;
}

Money& Money::operator++() {
  SetTotalKopeks(TotalKopeks() + 1);
  return *this;
}

Money& Money::operator--() {
  SetTotalKopeks(TotalKopeks() - 1);
  return *this;
}

Money Money::operator-(unsigned int kopeks) const {
  return SubtractKopeks(kopeks);
}

Money Money::operator-(const Money& other) const {
  Money result(*this);
  result.SetTotalKopeks(TotalKopeks() - other.TotalKopeks());
  return result;
}

int64_t Money::TotalKopeks() const {
  return static_cast<int64_t>(rubles_) * kKopeksPerRuble + kopeks_;
}

void Money::SetTotalKopeks(int64_t total_kopeks) {
  if (total_kopeks < 0) {
    total_kopeks = 0;
  } else if (total_kopeks > kMaxTotalKopeks) {
    total_kopeks = kMaxTotalKopeks;
  }
  rubles_ = static_cast<unsigned int>(total_kopeks / kKopeksPerRuble);
  kopeks_ = static_cast<short>(total_kopeks % kKopeksPerRuble);
}

void Money::Normalize() {
  if (kopeks_ < 0 || kopeks_ >= kKopeksPerRuble) {
    SetTotalKopeks(TotalKopeks());
  }
}

std::ostream& operator<<(std::ostream& os, const Money& money) {
  os << money.Rubles() << " руб. ";
  if (money.Kopeks() < 10) {
    os << '0';
  }
  os << money.Kopeks() << " коп.";
  return os;
}

}

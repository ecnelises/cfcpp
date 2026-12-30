// A constexpr definition outside the class need not be the first
// declaration. The client must be able to odr-use the member by address.
namespace abi {
struct Format {
  int bits;
};
class Number {
  static const Format format;

public:
  static const Format *get() { return &format; }
};
struct Flags {
  static const int values[2];
  static const long answer;
};
extern const volatile int shared;
extern int &alias;
extern const int *original();
#ifdef PROVIDER
constexpr Format Number::format{32};
constexpr int Flags::values[2] = {2, 3};
constexpr long Flags::answer = 5;
const volatile int shared = 1;
int storage = 1;
constexpr int &alias = storage;
const int *original() { return Flags::values; }
#endif
} // namespace abi

#ifndef PROVIDER
int main() {
  using namespace abi;
  if (original() != Flags::values)
    return 1;
  return Number::get()->bits + Flags::values[1] + Flags::answer + shared + alias;
}
#endif

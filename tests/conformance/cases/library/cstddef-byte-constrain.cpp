/* cf-test
purpose = "Shift counts and to_integer result types have integral constraints."
clauses = ["support.types.byteops"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
template <class T>
concept Shift = requires(std::byte b, T s) {
  b << s;
  b >> s;
  b <<= s;
  b >>= s;
  std::to_integer<T>(b);
};
template <class T>
concept Converts = requires(std::byte b) { std::to_integer<T>(b); };
static_assert(Shift<unsigned> && !Shift<float> && !Shift<int *> &&
              !Converts<double> && !Converts<std::byte>);
int main() { return 42; }

/* cf-test
purpose = "Resolve C function addresses stored in constant scalar and aggregate initializers."
clauses = ["expr.call", "cstring.syn", "expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
constexpr auto length = &std::strlen;
struct Operations {
  decltype(&std::memcmp) compare;
  decltype(&std::memcpy) copy;
};
constexpr Operations ops{&std::memcmp, &std::memcpy};
int main() {
  char b[4]{};
  auto n = length("abc");
  if (n != 3 || length != &std::strlen || ops.copy(b, "abc", n) != b)
    return 1;
  return ops.compare(b, "abc", n) == 0 ? 42 : 2;
}

/* cf-test
purpose = "A type-erased formatter sees integral promotions and retains floating precision."
clauses = ["format.arg.store", "format.args", "format.arg"]
mode = "run"
result = 42
hosted = true
*/
#include <format>

struct Kind {
  template <class T> int operator()(T) const {
    if constexpr (std::is_same_v<T, int>)
      return 1;
    if constexpr (std::is_same_v<T, unsigned int>)
      return 2;
    if constexpr (std::is_same_v<T, float>)
      return 4;
    if constexpr (std::is_same_v<T, long double>)
      return 8;
    if constexpr (std::is_same_v<T, const void *>)
      return 16;
    return 0;
  }
};
int main() {
  short n = -2;
  unsigned char b = 1;
  float f = 1.0f;
  long double d = 2.0L;
  void *p = &n;
  auto s = std::make_format_args(n, b, f, d, p);
  std::format_args args = s;
  for (int i = 0; i < 5; ++i)
    if (std::visit_format_arg(Kind{}, args.get(i)) != (1 << i))
      return i + 1;
  return 42;
}

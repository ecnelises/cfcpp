/* cf-test
purpose = "Argument visitation recovers promoted values and the empty alternative."
clauses = ["format.args", "format.arg", "format.arg.store"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
int main() {
  const char *s = "42";
  int x = 21;
  long long n = -22;
  std::string text = "Z";
  auto st = std::make_format_args(s, x, n, text);
  std::basic_format_args args(st);
  static_assert(std::is_same_v<decltype(args), std::format_args>);
  auto type = [](auto v) {
    using T = decltype(v);
    if constexpr (std::is_same_v<T, int>)
      return v;
    else if constexpr (std::is_same_v<T, long long>)
      return -int(v);
    else if constexpr (std::is_same_v<T, const char *>)
      return 1;
    else if constexpr (std::is_same_v<T, std::string_view>)
      return 2;
    else if constexpr (std::is_same_v<T, std::monostate>)
      return 3;
    else
      return 0;
  };
  if (args.get(0).visit(type) != 1 || args.get(3).visit(type) != 2 ||
      args.get(4).visit(type) != 3)
    return 1;
  return args.get(1).visit(type) + args.get(2).visit<int>(type) - 1;
}

/* cf-test
purpose = "Use handles for extended format arguments and apply the format of the corresponding standard type."
clauses = ["stdfloat.syn", "format.formatter.spec", "format.arg", "format.functions"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <stdfloat>
#include <type_traits>
struct IsHandle {
  template <class T> bool operator()(T) const {
    return std::is_same_v<T,
                          std::basic_format_arg<std::format_context>::handle>;
  }
};
int main() {
  std::float32_t x = 0.1f32;
  std::float64_t y = 3.25f64;
  auto store = std::make_format_args(x, y);
  std::format_args args = store;
  if (!std::visit_format_arg(IsHandle{}, args.get(0)) ||
      !std::visit_format_arg(IsHandle{}, args.get(1)))
    return 1;
  if (std::format("{} {:.3f}", x, y) != "0.1 3.250")
    return 2;
  if (std::format(L"{} {:g}", x, y) != L"0.1 3.25")
    return 3;
  return std::vformat("{1:+.1f}", args) == "+3.2" ? 42 : 4;
}

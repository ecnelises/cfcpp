/* cf-test
purpose = "List initialization prefers a string constructor over a narrowing boolean conversion"
clauses = ["variant.ctor","variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
#include <string>
int main() {
  std::variant<std::string, int> x = "42";
  return std::visit(
      [](const auto &n) {
        if constexpr (std::is_integral_v<std::remove_cvref_t<decltype(n)>>)
          return int(n);
        else
          return n == "42" ? 42 : 1;
      },
      x);
}

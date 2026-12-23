/* cf-test
purpose = "Copy assignment reconstructs a nonassignable repeated element"
clauses = ["range.repeat.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct X {
  const int n;
};
int main() {
  auto a = std::views::repeat(X{42}, 3);
  auto b = std::views::repeat(X{20}, 3);
  b = a;
  return b[1].n;
}

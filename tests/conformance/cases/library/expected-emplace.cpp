/* cf-test
purpose = "A nonthrowing emplacement changes the active member and returns a reference during constant evaluation."
clauses = ["expected.object.assign"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
constexpr int f() {
  std::expected<long, int> x(std::unexpect, 3);
  return x.emplace(42);
}
static_assert(f() == 42);
int main() { return f(); }

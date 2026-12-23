/* cf-test
purpose = "Dropping from an iota with a different bound type keeps its sentinel"
clauses = ["range.drop.overview","range.iota.sentinel"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto v = std::views::iota(3, 52L) | std::views::drop(39);
  return *v.begin();
}

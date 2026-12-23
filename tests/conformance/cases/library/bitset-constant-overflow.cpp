/* cf-test
purpose = "Catch an overflow exception during constant evaluation."
clauses = ["bitset.members","expr.const"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <bitset>
#include <stdexcept>
constexpr bool test() {
  try {
    std::bitset<66> x;
    x.set(65);
    x.to_ullong();
  } catch (const std::overflow_error &) {
    return true;
  }
  return false;
}
static_assert(test());
int main() { return test() ? 42 : 1; }

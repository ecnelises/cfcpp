/* cf-test
purpose = "Expose monostate, free comparisons and its hash from utility."
clauses = ["utility.syn", "variant.monostate", "variant.monostate.relops"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <utility>
static_assert(std::operator==(std::monostate{}, std::monostate{}));
static_assert(std::operator<=>(std::monostate{}, std::monostate{}) == 0);
int main() {
  std::monostate a, b;
  return std::hash<std::monostate>{}(a) == std::hash<std::monostate>{}(b) ? 42
                                                                          : 1;
}

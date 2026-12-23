/* cf-test
purpose = "Check both meeting and missing a requested power-of-two alignment."
clauses = ["ptr.align"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <memory>
int main() {
  alignas(16) int a[2]{};
  return std::is_sufficiently_aligned<16>(a) &&
                 !std::is_sufficiently_aligned<16>(a + 1)
             ? 42
             : 1;
}

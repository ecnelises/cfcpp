/* cf-test
purpose = "The hidden swap exchanges an engaged and a failed result of unequal alternative sizes."
clauses = ["expected.object.swap"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<int, long> a(12), b(std::unexpect, 30);
  using std::swap;
  swap(a, b);
  return a.error() + *b;
}

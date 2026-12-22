/* cf-test
purpose = "All four cvref overloads pass the selected value category to the transformation."
clauses = ["expected.object.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct F {
  int operator()(int &) const { return 1; }
  int operator()(const int &) const { return 2; }
  int operator()(int &&) const { return 4; }
  int operator()(const int &&) const { return 8; }
};
int main() {
  std::expected<int, int> a(1);
  const std::expected<int, int> b(2);
  int n = *a.transform(F{}) + *b.transform(F{}) + *std::move(a).transform(F{}) +
          *std::move(b).transform(F{});
  return n == 15 ? 42 : 1;
}

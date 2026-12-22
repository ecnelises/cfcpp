/* cf-test
purpose = "Initializer list overloads forward trailing arguments to both alternatives and to emplacement."
clauses = ["expected.object.cons","expected.object.assign"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct Total {
  int sum;
  Total(std::initializer_list<int> list, int initial) noexcept : sum(initial) {
    for (int i : list)
      sum += i;
  }
};
int main() {
  std::expected<Total, Total> a(std::in_place, {1, 2}, 3);
  std::expected<Total, Total> b(std::unexpect, {4, 5}, 6);
  int c = b.error().sum + a->sum;
  return c + b.emplace({7, 8}, 6).sum;
}

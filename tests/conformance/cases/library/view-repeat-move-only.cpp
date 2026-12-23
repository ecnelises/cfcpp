/* cf-test
purpose = "A view can own an element with a deleted copy constructor"
clauses = ["range.repeat.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct M {
  int n;
  M(int a) : n(a) {}
  M(M &&) = default;
  M(const M &) = delete;
};
int main() {
  auto r = std::views::repeat(M(40), 2);
  return r.back().n + r.size();
}

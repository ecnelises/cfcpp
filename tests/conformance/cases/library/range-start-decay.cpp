/* cf-test
purpose = "Decay-copy an iterator returned by reference before the range can change"
clauses = ["range.access.begin"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Iter {
  int *p;
  int *&begin() noexcept { return p; }
  int *end() noexcept { return p + 1; }
};
int main() {
  int n = 42;
  Iter i{&n};
  static_assert(std::same_as<decltype(std::ranges::begin(i)), int *>);
  int *p = std::ranges::begin(i);
  i.p = nullptr;
  return *p;
}

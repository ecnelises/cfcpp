/* cf-test
purpose = "A single-pass counter with void postincrement does not model forward iteration"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
struct Value {
  using difference_type = int;
  int n;
  Value &operator++() {
    ++n;
    return *this;
  }
  void operator++(int) { ++n; }
  friend bool operator==(Value v, int i) { return v.n == i; }
};
int main() {
  auto s = v::iota(Value{40}, 43);
  static_assert(r::input_range<decltype(s)>);
  static_assert(!r::forward_range<decltype(s)>);
  auto i = s.begin();
  i++;
  i++;
  return (*i).n;
}

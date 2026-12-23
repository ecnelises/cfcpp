/* cf-test
purpose = "Supply a size separately for an unsized borrowed range"
clauses = ["range.subrange.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct End {
  int *p;
  friend constexpr bool operator==(int *i, End e) { return i == e.p; }
};
struct R {
  int *p;
  int *begin() const { return p; }
  End end() const { return {p + 2}; }
};
int main() {
  int a[]{40, 2};
  R x{a};
  r::subrange s(x, 2u);
  return s.front() + s.size();
}

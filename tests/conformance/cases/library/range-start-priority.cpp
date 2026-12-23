/* cf-test
purpose = "Prefer valid member iterators over matching argument-dependent alternatives"
clauses = ["range.access.begin","range.access.end"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct R {
  int a[2];
  int *begin() { return a; }
  int *end() { return a + 2; }
  friend int *begin(R &r) { return r.a + 1; }
  friend int *end(R &r) { return r.a + 1; }
};
int main() {
  R r{{42, 0}};
  return std::ranges::end(r) - std::ranges::begin(r) == 2
             ? *std::ranges::begin(r)
             : 0;
}

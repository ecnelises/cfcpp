/* cf-test
purpose = "Omit back and size when an unsized sentinel differs from its iterator"
clauses = ["view.interface","range.refinements"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct End {
  int *p;
  friend bool operator==(int *i, End e) { return i == e.p; }
};
struct R : std::ranges::view_interface<R> {
  int *p;
  int *begin() { return p; }
  End end() { return {p + 1}; }
};
template <class T>
concept Last = requires(T &t) { t.back(); };
static_assert(!Last<R>);
static_assert(!std::ranges::sized_range<R>);
int main() {
  int n = 42;
  R r{{}, &n};
  return r ? r.front() : 1;
}

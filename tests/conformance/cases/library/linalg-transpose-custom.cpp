/* cf-test
purpose = "Wrap an unfamiliar layout, forward mapping equality and unwrap on a second transpose."
clauses = ["linalg.transp.layout.transpose", "linalg.transp.transposed"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
struct Custom {
  template <class E> struct mapping : layout_right::mapping<E> {
    using layout_type = Custom;
    constexpr explicit mapping(const E &e) : layout_right::mapping<E>(e) {}
    friend constexpr bool operator==(const mapping &a, const mapping &b) {
      return a.extents() == b.extents();
    }
  };
};
constexpr bool check() {
  using E = extents<int, 2, 3>;
  using F = extents<int, 3, 2>;
  int data[6]{};
  mdspan<int, E, Custom> a(data, Custom::mapping<E>(E{}));
  auto t = transposed(a);
  static_assert(
      is_same_v<decltype(t), mdspan<int, F, layout_transpose<Custom>>>);
  if (t.mapping() != t.mapping() || t.stride(0) != 1 || t.stride(1) != 3)
    return false;
  if (t.mapping().nested_mapping() != a.mapping())
    return false;
  auto b = transposed(t);
  static_assert(is_same_v<decltype(a), decltype(b)>);
  t[2, 1] = 42;
  return data[5] == 42 && b[1, 2] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }

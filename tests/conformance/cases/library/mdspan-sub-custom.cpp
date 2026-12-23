/* cf-test
purpose = "Dispatch to a user layout by argument-dependent lookup and constrain unsliceable layouts."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.sliceable", "mdspan.sub.map.result"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
namespace custom {
struct Offset {
  template <class E> struct mapping {
    using extents_type = E;
    using layout_type = Offset;
    E shape;
    int origin;
    constexpr const E &extents() const { return shape; }
    constexpr int operator()(int i) const { return i + origin; }
    template <class S>
    friend constexpr auto submdspan_mapping(const mapping &m, S s) {
      auto r = submdspan_mapping(layout_right::mapping<E>(m.shape), s);
      r.offset += m.origin;
      return r;
    }
  };
};
struct NoSlice {
  template <class E> struct mapping {
    using extents_type = E;
    using layout_type = NoSlice;
    E shape;
  };
};
} // namespace custom
template <class T>
concept Sliceable = requires(T x) { submdspan(x, full_extent); };
using Shape = extents<int, 5>;
static_assert(!Sliceable<mdspan<int, Shape, custom::NoSlice>>);
static_assert(Sliceable<mdspan<int, Shape, custom::Offset>>);
constexpr bool check() {
  int data[9]{};
  mdspan<int, Shape, custom::Offset> x(
      data, custom::Offset::mapping<Shape>{Shape{}, 3});
  auto y = submdspan(x, pair{1, 4});
  static_assert(is_same_v<typename decltype(y)::layout_type, layout_right>);
  y[2] = 42;
  return y.data_handle() == data + 4 && data[6] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }

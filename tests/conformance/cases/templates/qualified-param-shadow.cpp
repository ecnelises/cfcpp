/* cf-test
purpose = "Anchor resolved type qualifiers in qualified_id so a global type sharing a template parameter's name is not re-interpreted as that parameter."
clauses = ["basic.lookup.qual", "temp.res"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T> struct DropRef {
  using type = T;
};
template <class T> struct DropRef<T &> {
  using type = T;
};
template <class T> using DropRef_t = typename DropRef<T>::type;

template <class V> using Tag = typename DropRef_t<V>::tag;
template <class V> concept HasTag = requires { typename DropRef_t<V>::tag; };

struct V {
  using tag = int;
  static constexpr int val = 42;
};

namespace A {
using B = V;
}

template <class V> constexpr int from_decltype(V x) {
  return decltype(x)::val;
}

template <class V> constexpr int from_alias() { return A::B::val; }

static_assert(HasTag<V>);
static_assert(HasTag<V &>);
static_assert(sizeof(Tag<V &>) == sizeof(int));
static_assert(from_decltype(V{}) == 42);
static_assert(from_alias<int>() == 42);

int main() {
  Tag<V &> x = from_decltype(V{});
  if (x != 42 || from_alias<double>() != 42)
    return 1;
  return x;
}

/* cf-test
purpose = "Aggregate deduction supports brace elision for aggregate bases and fixed-bound array members."
clauses = ["over.match.class.deduct", "dcl.init.aggr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Pair {
  int a;
  int b;
};
template <class T> struct D : Pair {
  T c;
};
template <class A, class B> struct TBase {
  A first;
  B second;
};
template <class A, class B, class C> struct TD : TBase<A, B> {
  C third;
};
template <class T> struct Pair2 {
  T values[2];
};
constexpr D d{10, 20, 12L};
static_assert(std::is_same_v<decltype(d), const D<long>>);
constexpr TD td{10, 20L, 12};
static_assert(std::is_same_v<decltype(td), const TD<int, long, int>>);
constexpr Pair2 p{10, 32};
static_assert(std::is_same_v<decltype(p), const Pair2<int>>);
int main() {
  int x = d.a + d.b + static_cast<int>(d.c);
  int y = td.first + static_cast<int>(td.second) + td.third;
  int z = p.values[0] + p.values[1];
  return (x == 42 && y == 42 && z == 42) ? 42 : 1;
}

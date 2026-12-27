/* cf-test
purpose = "Use the same conversion sequence comparison for deduction guides and ordinary functions."
clauses = ["over.match.class.deduct", "over.ics.rank", "over.ics.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
#include <type_traits>

struct Source { operator int() const { return 1; } };
template <class T> struct Scalar { Scalar(Source) {} };
Scalar(long) -> Scalar<long>;
Scalar(int) -> Scalar<int>;

template <class T> struct ByRef { ByRef(Source) {} };
ByRef(const int &) -> ByRef<long>;
ByRef(int &&) -> ByRef<int>;

template <class T> struct List { List(std::initializer_list<Source>) {} };
List(std::initializer_list<int>) -> List<int>;
List(std::initializer_list<long>) -> List<long>;

int main() {
  Scalar value(Source{});
  ByRef ref{Source{}};
  List list{Source{}, Source{}};
  static_assert(std::is_same_v<decltype(value), Scalar<int>>);
  static_assert(std::is_same_v<decltype(ref), ByRef<int>>);
  static_assert(std::is_same_v<decltype(list), List<int>>);
  return 42;
}

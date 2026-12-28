/* cf-test
purpose = "Class deduction compares mixed base adjustments at corresponding positions in both list orders."
clauses = ["over.match.class.deduct", "over.ics.list", "over.ics.rank"]
mode = "run"
result = 42
*/
#include <initializer_list>
#include <type_traits>
struct Root {};
struct Mid : Root {};
struct Leaf : Mid {};
template<class T> struct List {
  List(std::initializer_list<T *>) {}
};
List(std::initializer_list<Root *>) -> List<Root>;
List(std::initializer_list<Mid *>) -> List<Mid>;

int main() {
  Leaf leaf;
  Mid mid;
  List a{&mid, &leaf};
  List b{&leaf, &mid};
  static_assert(std::is_same_v<decltype(a), List<Mid>>);
  static_assert(std::is_same_v<decltype(b), List<Mid>>);
  return 42;
}

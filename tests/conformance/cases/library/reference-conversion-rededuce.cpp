/* cf-test
purpose = "Use the selected result's actual category to distinguish a bound object from a temporary pointer after indirect deduction."
clauses = ["dcl.init.ref", "meta.unary.prop", "temp.deduct.conv"]
years = [23,26]
mode = "run"
result = 42
*/
#include <type_traits>
struct View {
  template<class T> requires std::is_same_v<T, int>
  operator T &() const;
};
template<class T> using Pair = T[2];
struct Row {
  template<class T> operator Pair<T> &() const;
};
static_assert(std::is_convertible_v<View, const int &>);
static_assert(!std::reference_converts_from_temporary_v<const int &, View>);
static_assert(!std::reference_constructs_from_temporary_v<const int &, View>);
static_assert(std::reference_converts_from_temporary_v<int *const &, Row>);
static_assert(std::reference_constructs_from_temporary_v<int *&&, Row>);
int main() { return 42; }

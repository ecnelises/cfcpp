/* cf-test
purpose = "The non-reference destination permits array decay and a temporary pointer, but a mutable lvalue reference cannot bind to that pointer."
clauses = ["dcl.init.ref", "temp.deduct.conv", "over.match.conv", "conv.array"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> using Pair = T[2];
int values[2] = {12, 30};
struct View {
  template<class T> operator Pair<T> &() const { return values; }
};
static_assert(std::is_convertible_v<View, int *const &>);
static_assert(std::is_convertible_v<View, int *&&>);
static_assert(!std::is_convertible_v<View, int *&>);
int main() {
  int *const &a = View{};
  int *&&b = View{};
  return a == values && b == values ? a[0] + b[1] : 1;
}

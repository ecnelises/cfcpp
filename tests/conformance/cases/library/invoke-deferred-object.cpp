/* cf-test
purpose = "Deduce a member pointer result without instantiating a dereference body"
clauses = ["meta.rel", "meta.trans.other", "func.require"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  int a;
};
template <class T> struct Pointer {
  T &operator*() const noexcept { static_assert(sizeof(T) == 0); }
};
static_assert(
    std::is_same_v<std::invoke_result_t<int X::*, Pointer<X>>, int &>);
int main() { return 42; }

/* cf-test
purpose = "Primary categories and cvref transformations need no data layout."
clauses = ["temp.inst","meta.unary.cat"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
template <class T> struct A {
  static_assert(sizeof(T) > 8);
};
using B = A<unsigned>;
static_assert(std::is_class_v<B> && !std::is_union_v<B> &&
              std::is_same_v<B, std::remove_cvref_t<B const &&>>);
int main() { return 42; }

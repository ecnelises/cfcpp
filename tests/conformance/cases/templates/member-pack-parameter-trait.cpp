/* cf-test
purpose = "Read a nested trait value from a template-id with an expanded argument list."
clauses = ["temp.variadic", "temp.arg.nontype"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<class U = T,
           std::enable_if_t<
               std::conjunction<std::is_default_constructible<U>,
                                std::is_default_constructible<R>...>::value,
               int> = 0>
  X() {}
};
int main() {
  X<int, long> x;
  return 42;
}

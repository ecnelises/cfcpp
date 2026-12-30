/* cf-test
purpose = "Bind the arguments of an alias even when the alias discards its first argument."
clauses = ["temp.variadic", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>
template<bool, class V> using Alias = V;
template<class T, class... R> struct X {
  template<class U = T,
           Alias<std::conjunction_v<std::is_default_constructible<U>,
                                    std::is_default_constructible<R>...>,
                 int> = 0>
  X() {}
};
int main() {
  X<int, long> x;
  return 42;
}

/* cf-test
purpose = "The same enclosing pack can appear in two expansions in one argument list."
clauses = ["temp.variadic"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class...> struct Y {};
template<class T, class... R> struct X {
  template<
      class U = T,
      std::enable_if_t<std::is_same_v<Y<R..., R...>, Y<long, long>>, int> = 0>
  int f(int) {
    return 42;
  }
  int f(...) { return 2; }
};
int main() {
  X<int, long> x;
  return x.f(0);
}

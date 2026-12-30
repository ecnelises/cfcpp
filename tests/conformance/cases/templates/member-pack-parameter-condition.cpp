/* cf-test
purpose = "Evaluate an alias trait over the inner parameter and expanded outer types."
clauses = ["temp.deduct", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class... T> using All = std::conjunction<std::is_integral<T>...>;
template<class T, class... R> struct X {
  template<class U = T, std::enable_if_t<All<U, R...>::value, int> = 0>
  int f(int) {
    return 42;
  }
  int f(...) { return 2; }
};
int main() {
  X<int, char, long> x;
  return x.f(0);
}

/* cf-test
purpose = "Probe the members of an object initialized by an empty pack."
clauses = ["temp.variadic","dcl.ambig.res"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct C {
  int n = 42;
  void push_back(int) {}
};
template <class T> int g(T &t) {
  if constexpr (requires { t.push_back(1); })
    return 42;
  else
    return 1;
}
template <class T, class... A> int f(A &&...args) {
  T c(std::forward<A>(args)...);
  return g(c);
}
int main() { return f<C>(); }

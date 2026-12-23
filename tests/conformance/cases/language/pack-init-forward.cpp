/* cf-test
purpose = "Value-initialize an object after expanding an empty forward expression."
clauses = ["temp.variadic","dcl.ambig.res"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
struct C {
  int n = 42;
};
template <class T, class... A> int f(A &&...args) {
  T c(std::forward<A>(args)...);
  return c.n;
}
int main() { return f<C>(); }

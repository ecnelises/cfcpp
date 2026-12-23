/* cf-test
purpose = "Preserve direct initialization of a dependent type after expanding an empty pack."
clauses = ["temp.variadic","dcl.ambig.res"]
mode = "run"
result = 42
*/
struct C {
  int x = 42;
};
template <class T, class... A> int f(A &&...args) {
  T c(static_cast<A &&>(args)...);
  return c.x;
}
int main() { return f<C>(); }

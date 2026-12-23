/* cf-test
purpose = "Preserve direct initialization of a local class after an empty pack expansion."
clauses = ["temp.variadic","dcl.ambig.res"]
mode = "run"
result = 42
*/
template <class... A> int f(A &&...args) {
  struct C {
    int x = 42;
  };
  C c(static_cast<A &&>(args)...);
  return c.x;
}
int main() { return f(); }

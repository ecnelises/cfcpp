/* cf-test
purpose = "Resolve the class through another member alias."
clauses = ["expr.prim.id", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class T> struct C {
  using U = T;
  using X = decltype(U::x);
};
struct A {
  int x;
};
int main() { return C<A>::X(42); }

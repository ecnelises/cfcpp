/* cf-test
purpose = "Reject a pack initializer that names a type outside the base list."
clauses = ["temp.variadic", "class.base.init"]
mode = "diagnose"
code = "E.sema"
*/
template <class... T> struct Mix {
  template <class... V> Mix(V... v) : T(v)... {} // cf-fail
};
struct X {
  X(int);
};
int main() {
  Mix<X> m(42);
  return 42;
}

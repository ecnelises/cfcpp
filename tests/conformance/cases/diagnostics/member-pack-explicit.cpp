/* cf-test
purpose = "A fixed explicit specifier over a class pack excludes a converting constructor."
clauses = ["temp.variadic", "temp.mem", "dcl.fct.spec"]
mode = "diagnose"
code = "E.type.conversion"
*/
template<class... T> struct A {
  int n;
  template<class V> explicit(((sizeof(T) > 4) || ...)) A(V x) : n(x) {}
};
int main() {
  A<int, double> a = 42; // cf-fail
  return a.n;
}

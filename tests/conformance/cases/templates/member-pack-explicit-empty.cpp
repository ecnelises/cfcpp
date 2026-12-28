/* cf-test
purpose = "An empty disjunction in an explicit specifier permits implicit construction."
clauses = ["temp.variadic", "temp.mem", "dcl.fct.spec"]
mode = "run"
result = 42
*/
template<class... T> struct A {
  int n;
  template<class V> explicit(((sizeof(T) > 4) || ...)) A(V x) : n(x) {}
};
int main() {
  A<> a = 42;
  return a.n;
}

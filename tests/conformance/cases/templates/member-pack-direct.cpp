/* cf-test
purpose = "Construct directly when a class pack makes the selected constructor explicit."
clauses = ["temp.variadic", "temp.mem", "dcl.fct.spec"]
mode = "run"
result = 42
*/
template<class... T> struct A {
  int n;
  template<class V> explicit(((sizeof(T) > 4) || ...)) A(V x) : n(x) {}
};
int main() {
  A<int, double> a(42);
  return a.n;
}

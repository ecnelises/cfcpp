/* cf-test
purpose = "A dependent explicit condition can use the enclosing pack and the deduced type."
clauses = ["temp.variadic", "temp.mem", "dcl.fct.spec"]
mode = "run"
result = 42
*/
template<class... T> struct A {
  int n;
  template<class V> explicit(((sizeof(T) > sizeof(V)) || ...)) A(V x) : n(x) {}
};
int main() {
  A<int, short> a = 42;
  return a.n;
}

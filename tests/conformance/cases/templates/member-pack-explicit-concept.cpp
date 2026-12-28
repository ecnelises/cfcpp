/* cf-test
purpose = "A fixed explicit condition can fold a concept over an enclosing pack."
clauses = ["temp.variadic", "temp.mem", "dcl.fct.spec"]
mode = "run"
result = 42
*/
template<class T>
concept Small = sizeof(T) < 2;
template<class... T> struct A {
  int n;
  template<class V> explicit((Small<T> || ...)) A(V x) : n(x) {}
};
int main() {
  A<int, short> a = 42;
  return a.n;
}

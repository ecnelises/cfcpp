/* cf-test
purpose = "Defer a call if its parameter type is dependent."
clauses = ["temp.res", "temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(X x) { return x.n; }
} // namespace N
template<class T> struct A {
  int f(T, int);
  int z = 42;
};
template<class T> int A<T>::f(T t, int n) { return missing(t); }
int main() { return 42; }

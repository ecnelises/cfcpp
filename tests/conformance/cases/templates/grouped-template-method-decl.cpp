/* cf-test
purpose = "Resolve an ordinary out-of-class definition against a grouped declaration."
clauses = ["temp.fct", "temp.mem"]
mode = "run"
result = 42
*/
struct A {
  template<class T> T(f)(T);
};
template<class T> T A::f(T x) { return x; }
int main() { return A{}.f(42); }

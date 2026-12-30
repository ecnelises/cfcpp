/* cf-test
purpose = "Group the complete qualified member name in its out-of-class definition."
clauses = ["temp.fct", "temp.mem"]
mode = "run"
result = 42
*/
struct A {
  template<class T> T f(T);
};
template<class T> T(A::f)(T x) { return x; }
int main() { return A{}.f(42); }

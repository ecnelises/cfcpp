/* cf-test
purpose = "Enable the constrained overload for a later class with a field."
clauses = ["temp.dep", "temp.constr"]
mode = "run"
result = 42
*/
template<class T>
concept C = requires { T::x; };
template<C T> int f(T x) { return x.x; }
int f(...) { return 0; }
struct A {
  int x;
};
int main() { return f(A{42}); }

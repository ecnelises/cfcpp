/* cf-test
purpose = "Defer a call in a nested class with an argument of the outer parameter type."
clauses = ["class.nest", "temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct S {
  struct N {
    int g(T y) { return missing(y); }
  };
  int f(T x) { return x; }
};
int main() { return 42; }

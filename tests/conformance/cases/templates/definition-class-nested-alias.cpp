/* cf-test
purpose = "Interpret the enclosing class alias as a functional conversion."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct S {
  struct N {
    int g() { return missing(42); }
  };
  int f(T x) { return x; }
  using missing = int;
};
int main() { return S<int>::N{}.g(); }

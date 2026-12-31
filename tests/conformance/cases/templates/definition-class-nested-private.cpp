/* cf-test
purpose = "Find a private declaration of the enclosing class."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct S {
  struct N {
    int g() { return missing(42); }
  };
  int f(T x) { return x; }

private:
  static int missing(int x) { return x; }
};
int main() { return S<int>::N{}.g(); }

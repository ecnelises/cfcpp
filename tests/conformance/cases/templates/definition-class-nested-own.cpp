/* cf-test
purpose = "Use a member declared later in the nested class."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct S {
  struct N {
    int g() { return missing(42); }
    static int missing(int x) { return x; }
  };
  int f(T x) { return x; }
};
int main() { return S<int>::N{}.g(); }

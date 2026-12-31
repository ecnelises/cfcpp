/* cf-test
purpose = "Retain later members after a trailing requires-clause."
clauses = ["class.mem", "temp.constr"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(T x)
    requires(sizeof(T) > 0)
  {
    int n = x;
    return missing(n);
  }
  static int missing(int x) { return x; }
};
int main() { return S<int>{}.f(42); }

/* cf-test
purpose = "Retain later members after a parenthesized exception specification."
clauses = ["class.mem", "except.spec"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(T x) noexcept(true) {
    int n = x;
    return missing(n);
  }
  static int missing(int x) { return x; }
};
int main() { return S<int>{}.f(42); }

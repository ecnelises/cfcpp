/* cf-test
purpose = "Use a static member declared before the caller."
clauses = ["class.mem", "class.member.lookup"]
mode = "run"
result = 42
*/
template<class T> struct S {
  static int missing(int x) { return x; }
  int f(T x) {
    int n = x;
    return missing(n);
  }
};
int main() { return S<int>{}.f(42); }

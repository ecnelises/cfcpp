/* cf-test
purpose = "Bind a fixed call to the later static member."
clauses = ["class.mem", "class.member.lookup"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(T x) {
    int n = x;
    return missing(n);
  }
  static int missing(int x) { return x; }
};
int main() { return S<int>{}.f(42); }

/* cf-test
purpose = "Use a later class alias in a functional conversion."
clauses = ["class.mem"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(T x) {
    int n = x;
    return missing(n);
  }
  using missing = int;
};
int main() { return S<int>{}.f(42); }

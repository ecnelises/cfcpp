/* cf-test
purpose = "Bind a call to a following data member."
clauses = ["class.mem"]
mode = "run"
result = 42
*/
static int missing(int x) { return x; }
template<class T> struct S {
  int f(T x) {
    int n = x;
    return missing(n);
  }
  int (*missing)(int);
};
int main() { return S<int>{::missing}.f(42); }

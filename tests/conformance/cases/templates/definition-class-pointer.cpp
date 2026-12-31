/* cf-test
purpose = "Call through a data member with function pointer type."
clauses = ["class.mem"]
mode = "run"
result = 42
*/
static int missing(int x) { return x; }
template<class T> struct S {
  int (*missing)(int);
  int f(T x) {
    int n = x;
    return missing(n);
  }
};
int main() { return S<int>{::missing}.f(42); }

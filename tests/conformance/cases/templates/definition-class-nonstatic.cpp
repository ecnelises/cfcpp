/* cf-test
purpose = "Find a later member whose parameter type is dependent."
clauses = ["class.mem"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(T x) {
    int n = x;
    return missing(n);
  }
  int missing(T x) { return x; }
};
int main() { return S<int>{}.f(42); }

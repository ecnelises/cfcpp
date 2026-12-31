/* cf-test
purpose = "Preserve a conversion through an alias of the class parameter."
clauses = ["class.mem"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(T x) {
    int n = x;
    return missing(n);
  }
  using missing = T;
};
int main() { return S<int>{}.f(42); }

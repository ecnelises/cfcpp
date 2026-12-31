/* cf-test
purpose = "Find a visible function when the class has no corresponding member."
clauses = ["class.mem", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
static int missing(int x) { return x; }
template<class T> struct S {
  int f(T x) {
    int n = x;
    return missing(n);
  }
};
int main() { return S<int>{}.f(42); }

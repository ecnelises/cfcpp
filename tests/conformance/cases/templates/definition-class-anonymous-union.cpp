/* cf-test
purpose = "Preserve an injected function pointer from an anonymous union."
clauses = ["class.mem", "class.union"]
mode = "run"
result = 42
*/
template<class T> struct S {
  union {
    int (*missing)(int);
  };
  int f(T x) {
    int n = x;
    return missing(n);
  }
};
int main() { return 42; }

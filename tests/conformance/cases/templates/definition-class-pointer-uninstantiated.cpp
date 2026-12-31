/* cf-test
purpose = "Preserve a callable data member of an unused class template."
clauses = ["class.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int (*unknown)(int);
  int f(T t) {
    int n = t;
    return unknown(n);
  }
};
int main() { return 42; }

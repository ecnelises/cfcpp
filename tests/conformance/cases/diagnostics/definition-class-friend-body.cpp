/* cf-test
purpose = "Keep a hidden friend definition out of ordinary lookup."
clauses = ["class.mem", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  friend int unknown(int n) { return n; }
  int f(T t) {
    int n = t;
    return unknown(n); // cf-fail
  }
};
int main() { return 42; }

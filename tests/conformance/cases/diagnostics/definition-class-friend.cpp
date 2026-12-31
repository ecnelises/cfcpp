/* cf-test
purpose = "A non-member friend declaration alone does not participate in ordinary lookup."
clauses = ["class.mem", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  friend int unknown(int);
  int f(T t) {
    int n = t;
    return unknown(n); // cf-fail
  }
};
int main() { return 42; }

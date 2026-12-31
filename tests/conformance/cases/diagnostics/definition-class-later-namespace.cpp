/* cf-test
purpose = "Reject a declaration appearing only after the class definition."
clauses = ["class.mem", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t) {
    int n = t;
    return unknown(n); // cf-fail
  }
};
int main() { return 42; }
int unknown(int n) { return n; }

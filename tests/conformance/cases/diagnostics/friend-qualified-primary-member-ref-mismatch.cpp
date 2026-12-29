/* cf-test
purpose = "Detect a conflicting member reference qualifier."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
struct A {
  template<class T> int f(T v) & { return v.n; }
};
class X {
  template<class T> friend int A::f(T) &&; // cf-fail
  int n = 42;
};
int main() { return 42; }

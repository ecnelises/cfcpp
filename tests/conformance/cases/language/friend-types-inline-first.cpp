/* cf-test
purpose = "Recognize a hidden friend with inline before friend."
clauses = ["class.friend", "basic.lookup.argdep"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
class X {
  int n = 42;
  inline friend int get(X x) { return x.n; }
};
int main() { return get(X{}); }

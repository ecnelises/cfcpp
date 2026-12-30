/* cf-test
purpose = "Reject bypassing an empty braced initializer."
clauses = ["stmt.dcl", "dcl.init.list"]
mode = "diagnose"
code = "E.jump.init"
*/
struct S {
  int x;
};
void set(int &v) { v = 42; }
int test(int n) {
  if (n)
    goto target; // cf-fail
  S a{};
  return 3;
target: {
  set(a.x);
  return a.x;
}
}
int main() { return test(1); }

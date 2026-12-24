/* cf-test
purpose = "Select a class scope using decltype in a member qualifier."
clauses = ["expr.ref", "basic.lookup.qual", "dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Base {
  int f() { return 42; }
};
struct Child : Base {
  int f() { return 1; }
};
int main() {
  Base b;
  Child x;
  return x.decltype(b)::f();
}

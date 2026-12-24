/* cf-test
purpose = "Continue looking for a member in the bases of the named intermediate class."
clauses = ["expr.ref", "basic.lookup.qual", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int f() { return 42; }
};
struct Middle : Base {};
struct D : Middle {
  int f() { return 1; }
};
int main() {
  D d;
  return d.Middle::f();
}

/* cf-test
purpose = "Reject the selected constructor when it is private."
clauses = ["over.match.copy", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
int f(int n) { return n + 1; }
void f();
class C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C);
int main() { return g(f); } // cf-fail

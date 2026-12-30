/* cf-test
purpose = "Reject ambiguous callback constructors in copy-initialization."
clauses = ["over.ics.rank", "over.match.copy"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(void (*)());
  C(int (*p)(int)) : n(p(41)) {}
};

int main() {
  C c = f; // cf-fail
  return 0;
}

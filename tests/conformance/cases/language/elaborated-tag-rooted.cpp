/* cf-test
purpose = "Accept global qualification on a visible class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
struct ::S s{42};
int main() { return s.n; }

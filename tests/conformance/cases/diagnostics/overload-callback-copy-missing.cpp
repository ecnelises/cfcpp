/* cf-test
purpose = "Reject copy-initialization when neither overload has the required parameter list and return type."
clauses = ["over.match.copy", "over.over"]
mode = "diagnose"
code = "E.overload.none"
*/
double f(int);
int f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};

int main() {
  C c = f; // cf-fail
  return c.n;
}

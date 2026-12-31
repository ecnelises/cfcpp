/* cf-test
purpose = "Reject member access on a declaration with a grouped function parameter."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
struct Num {
  int i;
};
struct Box {
  Num n;
};
int main() {
  Box obj(Num(g(int)));
  return obj.n.i; // cf-fail
}

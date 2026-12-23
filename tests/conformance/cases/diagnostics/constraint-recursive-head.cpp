/* cf-test
purpose = "Diagnose a cycle in the template head through argument-dependent lookup."
clauses = ["temp.constr.atomic", "temp.constr.constr", "expr.prim.req"]
mode = "diagnose"
code = "E.constraint.recursive"
*/
struct X {};
template <class T>
  requires requires(T x) { f(x); } // cf-fail
int f(T) {
  return 42;
}
int main() { return f(X{}); }

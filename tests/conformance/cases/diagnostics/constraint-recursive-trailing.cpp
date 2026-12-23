/* cf-test
purpose = "Diagnose a cycle through the trailing constraint of the same specialization."
clauses = ["temp.constr.atomic", "temp.constr.constr", "expr.prim.req"]
mode = "diagnose"
code = "E.constraint.recursive"
*/
struct X {};
template <class T>
int f(T t)
  requires requires { f(t); } // cf-fail
{
  return 42;
}
int main() { return f(X{}); }

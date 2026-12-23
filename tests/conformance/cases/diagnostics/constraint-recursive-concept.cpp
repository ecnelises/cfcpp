/* cf-test
purpose = "Report constraint recursion through a nested concept."
clauses = ["temp.constr.atomic", "temp.constr.constr", "expr.prim.req"]
mode = "diagnose"
code = "E.constraint.recursive"
*/
struct X {};
template <class T>
concept Available = requires(T t) { inspect(t); };
template <class T>
  requires Available<T> // cf-fail
int inspect(T) {
  return 42;
}
int main() { return inspect(X{}); }

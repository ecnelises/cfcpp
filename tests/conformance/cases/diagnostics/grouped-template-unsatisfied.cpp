/* cf-test
purpose = "Reject a call when the trailing constraint is unsatisfied."
clauses = ["dcl.meaning", "temp.constr"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T>
int(f)(T x)
  requires(sizeof(T) > 10)
{
  return x;
}
int main() { return f(42); } // cf-fail

/* cf-test
purpose = "Reject narrowing after substituting the argument of a callable object."
clauses = ["dcl.init.list", "expr.call", "temp.inst"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class C, class T> int invoke(C f, T n) {
  return f({n}); // cf-fail
}
struct Action { int operator()(int) const; };
int main() { return invoke(Action{}, 40.5); }

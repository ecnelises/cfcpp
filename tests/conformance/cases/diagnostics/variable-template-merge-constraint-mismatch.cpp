/* cf-test
purpose = "A variable template cannot be overloaded by changing its requires-clause."
clauses = ["temp.param", "temp.constr.decl"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T>
  requires(sizeof(T) > 0)
extern T v;
template<class T> // cf-fail
  requires(sizeof(T) > 1)
T v = 42;
int main() { return 42; }

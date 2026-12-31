/* cf-test
purpose = "A requires-clause with a true literal constrains a specialization of an unconstrained primary."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T> struct Choice {};
template<class U>
  requires true
struct Choice<U> {};
int main() { return 42; }

/* cf-test
purpose = "Reject the repeated requires-clause after parameter renaming."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<class T>
  requires C<T>
struct Choice {};
template<class U> // cf-fail
  requires C<U>
struct Choice<U> {};
int main() { return 42; }

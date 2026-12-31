/* cf-test
purpose = "Reject dropping a conjunct from the primary."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<class T>
concept E = sizeof(T) > 1;
template<class T>
  requires C<T> && E<T>
struct Choice {};
template<class U> // cf-fail
  requires C<U>
struct Choice<U> {};
int main() { return 42; }

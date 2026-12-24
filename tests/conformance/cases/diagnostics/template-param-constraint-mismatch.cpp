/* cf-test
purpose = "Reject a template more constrained than its parameter."
clauses = ["temp.arg.template", "temp.constr.order"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <class T>
concept D = C<T> && sizeof(T) > 2;
template <D T> constexpr int n = 42;
template <template <C U> auto V> struct X {};
X<n> bad; // cf-fail

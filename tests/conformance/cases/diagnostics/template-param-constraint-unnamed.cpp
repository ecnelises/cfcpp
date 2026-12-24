/* cf-test
purpose = "Compare nested constraints when names are omitted."
clauses = ["temp.arg.template", "temp.constr.order"]
mode = "diagnose"
code = "E.template"
years = [20, 23, 26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <class T>
concept D = C<T> && sizeof(T) > 2;
template <D> struct A {};
template <template <C> class T> struct X {};
X<A> bad; // cf-fail

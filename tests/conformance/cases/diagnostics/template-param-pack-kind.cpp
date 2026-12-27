/* cf-test
purpose = "A type pack in a template template parameter cannot match a constant parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
template <class, int> struct Mixed {};
template <template <class...> class C, class... Ts> using Forward = C<Ts...>;
using Bad = Forward<Mixed, int, char>; // cf-fail

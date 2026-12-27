/* cf-test
purpose = "Reject a forwarded constant template where the nested head requires a type template."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
template <int I> struct Value {};
template <template <class> class F> struct Wrap {};
template <template <template <class> class> class W, template <int> class G>
using Apply = W<G>; // cf-fail
using Bad = Apply<Wrap, Value>;

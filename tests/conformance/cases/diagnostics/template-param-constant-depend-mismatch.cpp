/* cf-test
purpose = "Reject mismatched dependent constant parameter types in template template arguments."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
template <class T, T *P> struct PtrOnly {};
template <template <class U, U> class C> struct Holder {};
Holder<PtrOnly> bad; // cf-fail

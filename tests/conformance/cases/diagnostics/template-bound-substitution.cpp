/* cf-test
purpose = "Reject a missing dependent constant parameter type even for a placeholder argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
template <class T, template <typename T::id> class F> struct Pick {};
template <auto> struct Any {};
Pick<int, Any> invalid; // cf-fail

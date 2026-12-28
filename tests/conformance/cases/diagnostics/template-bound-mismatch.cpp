/* cf-test
purpose = "Reject an integer parameter where the outer argument requires a pointer."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
template <class T, template <T> class F> struct Pick {};
template <int N> struct Int {};
Pick<int *, Int> invalid; // cf-fail

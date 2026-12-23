/* cf-test
purpose = "Reject specialization in an unrelated namespace"
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace N {
template <class T> inline constexpr int x = 0;
}
namespace Wrong {
template <> inline constexpr int N::x<int> = 42; // cf-fail
}

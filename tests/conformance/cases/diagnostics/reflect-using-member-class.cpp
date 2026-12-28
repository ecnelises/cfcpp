/* cf-test
purpose = "Reject direct reflection of a name introduced by using enum in a class."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
enum class E { x };
struct D {
  using enum E;
};
constexpr auto r = ^^D::x; // cf-fail

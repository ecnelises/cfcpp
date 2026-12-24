/* cf-test
purpose = "Retain an ambiguity outside a templated requirement."
clauses = ["expr.prim.req.type", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
struct Left {
  using Label = int;
};
struct Right {
  using Label = unsigned;
};
struct Both : Left, Right {};
constexpr bool b = requires { typename Both::Label; }; // cf-fail

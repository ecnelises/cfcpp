/* cf-test
purpose = "Diagnose reading an inactive anonymous union member in constant evaluation."
clauses = ["class.union.anon","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct S {
  union {
    int x;
    int y;
  };
};
constexpr S v{.x = 1};
static_assert(v.y == 1); // cf-fail

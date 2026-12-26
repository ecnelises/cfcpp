/* cf-test
purpose = "Reject a constant pointer downcast from a base subobject of an unrelated sibling class."
clauses = ["expr.static.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Base {
  int i;
};
struct Left {
  int n;
};
struct A : Left, Base {};
struct B : Left, Base {};
constexpr A a{};
constexpr const Base *p = &a;
constexpr auto q = static_cast<const B *>(p); // cf-fail

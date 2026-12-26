/* cf-test
purpose = "A zero-offset data member is not a derived object's base subobject."
clauses = ["expr.static.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Base {
  int i;
};
struct Derived : Base {};
struct Holder {
  Base member;
};
constexpr Holder h{};
constexpr auto &r = static_cast<const Derived &>(h.member); // cf-fail

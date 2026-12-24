/* cf-test
purpose = "Direct reflection respects member access"
clauses = ["expr.reflect"]
mode = "diagnose"
code = "E.member.access"
years = [26]
*/
struct A {
private:
  int i;
};
constexpr auto v = ^^A::i; // cf-fail

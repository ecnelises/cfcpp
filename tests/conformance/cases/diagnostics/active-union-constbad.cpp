/* cf-test
purpose = "Reject constant evaluation of a read from the inactive variant"
clauses = ["class.union","basic.life","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
union U {
  int a;
  int b;
};
constexpr U u{.b = 42};
static_assert(u.a == 42); // cf-fail
int main() { return u.b; }

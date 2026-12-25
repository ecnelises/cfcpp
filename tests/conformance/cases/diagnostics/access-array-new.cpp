/* cf-test
purpose = "Potentially invoked destructors must be accessible at an array new-expression."
clauses = ["class.access", "class.dtor", "expr.new"]
mode = "diagnose"
code = "E.member.access"
*/
class Secret { ~Secret() = default; };
int main() {
  Secret *items = new Secret[2]; // cf-fail
  (void)items;
}

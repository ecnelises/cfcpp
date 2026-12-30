/* cf-test
purpose = "The declarator after an unnamed class does not change the attribute target."
clauses = ["class.pre", "dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct [[no_unique_address]] { // cf-fail
  int n;
} obj;
int main() { return 42; }

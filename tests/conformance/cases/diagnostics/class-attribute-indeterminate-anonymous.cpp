/* cf-test
purpose = "An unnamed class definition cannot be declared indeterminate."
clauses = ["dcl.attr.indet", "class.pre"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
struct [[indeterminate]] { // cf-fail
  int n;
} obj;
int main() { return 42; }

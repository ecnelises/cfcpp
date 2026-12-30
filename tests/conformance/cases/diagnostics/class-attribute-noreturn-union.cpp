/* cf-test
purpose = "A union definition cannot be declared noreturn."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
union [[noreturn]] U { // cf-fail
  int n;
};
int main() { return 42; }

/* cf-test
purpose = "Validate each attribute on a packed class independently."
clauses = ["class.pre", "dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct [[gnu::packed, no_unique_address]] A { // cf-fail
  int a;
  char b;
};
int main() { return 42; }

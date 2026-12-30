/* cf-test
purpose = "A nested class definition is distinct from a non-static data member."
clauses = ["class.pre", "dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct Outer {
  class [[no_unique_address]] A {}; // cf-fail
};
int main() { return 42; }

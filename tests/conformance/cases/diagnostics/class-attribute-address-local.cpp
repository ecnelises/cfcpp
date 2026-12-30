/* cf-test
purpose = "A block-scope class cannot carry a non-static data member attribute."
clauses = ["class.pre", "dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
int f() {
  struct [[no_unique_address]] A {}; // cf-fail
  return 42;
}
int main() { return 42; }

/* cf-test
purpose = "Check no_unique_address on an unused class template."
clauses = ["class.pre", "dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
template<class T> struct [[no_unique_address]] A { // cf-fail
  T n;
};
int main() { return 42; }

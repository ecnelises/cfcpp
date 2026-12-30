/* cf-test
purpose = "Check the attribute without evaluating a dependent alignment."
clauses = ["class.pre", "dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
template<class T> struct alignas(T) [[no_unique_address]] A { // cf-fail
  T n;
};
int main() { return 42; }

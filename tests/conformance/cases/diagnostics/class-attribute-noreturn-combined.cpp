/* cf-test
purpose = "A recognized packing attribute does not absorb a function attribute."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
template<class T> struct [[gnu::packed, noreturn]] A { // cf-fail
  T n;
};
int main() { return 42; }

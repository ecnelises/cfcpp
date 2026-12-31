/* cf-test
purpose = "Check a fixed call in a conversion function."
clauses = ["class.mem", "class.conv.fct"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  operator int() { return missing(42); } // cf-fail
};
int main() { return 42; }

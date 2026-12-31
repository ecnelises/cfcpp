/* cf-test
purpose = "Check a fixed call in a destructor."
clauses = ["class.mem", "class.dtor"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  ~S() { missing(42); } // cf-fail
};
int main() { return 42; }

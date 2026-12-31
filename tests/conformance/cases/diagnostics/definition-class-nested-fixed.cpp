/* cf-test
purpose = "Diagnose a missing call within a member class template."
clauses = ["class.nest", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  template<class get> struct B {
    int f() { return missing(42); } // cf-fail
  };
};
int main() { return 42; }

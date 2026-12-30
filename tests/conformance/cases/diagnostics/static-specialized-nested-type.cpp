/* cf-test
purpose = "Require a matching nested member type."
clauses = ["temp.expl.spec", "class.static.data"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int g;
template<class T> struct O {
  struct R {
    static int n;
  };
};
template<> long O<int>::R::n = 42; // cf-fail
int main() { return 42; }

/* cf-test
purpose = "Do not count an ordinary nested class as an extra template."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
int g;
template<class T> struct O {
  struct R {
    static int n;
  };
};
template<> template<> int O<int>::R::n = 42; // cf-fail
int main() { return 42; }

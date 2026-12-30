/* cf-test
purpose = "Check the declared constructor parameters through the alias."
clauses = ["class.qual", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
int g;
template<class T> struct O {
  O(int);
};
using Y = O<int>;
template<> Y::O() {} // cf-fail
int main() { return 42; }

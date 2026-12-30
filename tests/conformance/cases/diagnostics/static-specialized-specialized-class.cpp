/* cf-test
purpose = "Do not count an explicitly specialized class as an enclosing primary."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A;
template<> struct A<int> {
  static int n;
};
template<> int A<int>::n = 42; // cf-fail
int main() { return 42; }

/* cf-test
purpose = "Reject template heads on an ordinary class's static data definition."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct A {
  static int n;
};
template<> int A::n = 42; // cf-fail
int main() { return 42; }

/* cf-test
purpose = "A skipped member cannot deduce its otherwise undetermined template parameter."
clauses = ["over.match.class.deduct", "dcl.type.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class X, class Y> struct Duo {
  X x;
  Y y;
};
auto p = Duo{.y = 3}; // cf-fail
int main() { return 0; }

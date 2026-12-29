/* cf-test
purpose = "A constructor cannot narrow an enumerator to bool."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
enum E { on = 2 };
struct X {
  explicit(on) X(int); // cf-fail
};
int main() { return 0; }

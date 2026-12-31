/* cf-test
purpose = "Diagnose two viable conversion directions."
clauses = ["expr.cond"]
mode = "diagnose"
code = "E.type.conditional"
*/
struct S {
  S(int);
  operator int() const;
};
int f(bool b, S s) { return b ? s : 42; } // cf-fail
int main() { return 42; }

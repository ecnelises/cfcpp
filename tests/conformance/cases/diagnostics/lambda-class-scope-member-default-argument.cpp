/* cf-test
purpose = "Reject a capture default in a member function default argument."
clauses = ["expr.prim.lambda.capture", "dcl.fct.default"]
mode = "diagnose"
code = "E.lambda.capture"
*/
struct X {
  int f(int i = [&] { return 42; }()) { return i; } // cf-fail
};
int main() { return X{}.f(); }

/* cf-test
purpose = "Diagnose distinct promoted destinations supplied by a right operand."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct Q {
  operator int() { return 2; }
  operator long() { return 3; }
};
int main() {
  int i = 40;
  return i += Q{}; // cf-fail
}

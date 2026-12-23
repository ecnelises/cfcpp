/* cf-test
purpose = "Search for a corresponding inequality in the class of the first operand."
clauses = ["over.match.oper", "over.match.best"]
mode = "diagnose"
code = "E.type.binary"
*/
struct A {
  bool operator==(int) const { return true; }
};
struct B : A {
  bool operator!=(int) const { return false; }
};
int main() {
  return 1 == B{}; // cf-fail
}

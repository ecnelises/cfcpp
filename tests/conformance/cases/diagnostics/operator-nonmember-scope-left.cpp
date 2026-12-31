/* cf-test
purpose = "Diagnose ambiguous inherited operator lookup for the actual left operand."
clauses = ["over.match.oper", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
struct A {
  bool operator==(const A &) const { return false; }
  int operator+(int) const { return 0; }
};
struct B {
  bool operator==(const B &) const { return false; }
  int operator+(int) const { return 0; }
};
struct S : A, B {
  bool test() { return *this == A{}; } // cf-fail
};
int main() { return 42; }

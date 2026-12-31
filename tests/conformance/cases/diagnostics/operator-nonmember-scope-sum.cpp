/* cf-test
purpose = "Reject ambiguous inherited addition on the derived operand."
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
  int f() { return *this + 42; } // cf-fail
};
int main() { return 42; }

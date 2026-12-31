/* cf-test
purpose = "Reject ambiguous member equality even outside the class."
clauses = ["over.match.oper"]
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
struct S : A, B {};
int main() {
  S a;
  return a == a ? 42 : 0; // cf-fail
}

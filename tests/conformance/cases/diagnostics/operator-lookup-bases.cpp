/* cf-test
purpose = "Detect ambiguous operator lookup before comparing the bases by conversion rank."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
struct A {
  int operator+(int);
};
struct B {
  int operator+(long);
};
struct D : A, B {};
int main() {
  D d;
  return d + 1; // cf-fail
}

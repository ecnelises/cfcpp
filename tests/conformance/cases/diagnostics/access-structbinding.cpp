/* cf-test
purpose = "A structured binding to private data members needs access."
clauses = ["class.access","dcl.struct.bind"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  int n = 42;
};
int main() {
  X x;
  auto [n] = x; // cf-fail
  return n;
}

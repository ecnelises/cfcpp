/* cf-test
purpose = "Check access on the written nested enum qualifier before resolving its enumerator."
clauses = ["expr.ref", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Box { enum Status { good = 42 }; };
int main() {
  Box b;
  return b.Status::good; // cf-fail
}

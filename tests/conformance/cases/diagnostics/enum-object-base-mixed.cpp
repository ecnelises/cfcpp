/* cf-test
purpose = "Reject mixed enumeration arithmetic in C++26 after qualified member lookup."
clauses = ["expr.ref", "expr.arith.conv"]
years = [26]
mode = "diagnose"
code = "E.type.enum.arithmetic"
*/
struct Left { enum Choice { answer = 42 }; };
struct Right { enum Choice { answer = 0 }; };
struct Both : Left, Right { int answer = 1; };
int main() {
  Both obj;
  return obj.Left::Choice::answer + obj.Right::Choice::answer; // cf-fail
}

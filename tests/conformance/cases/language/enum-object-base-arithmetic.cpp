/* cf-test
purpose = "Preserve the pre-C++26 usual arithmetic conversions for two distinct enumeration member types."
clauses = ["expr.ref", "expr.arith.conv"]
years = [20, 23]
mode = "run"
result = 42
*/
struct Left { enum Choice { answer = 42 }; };
struct Right { enum Choice { answer = 0 }; };
struct Both : Left, Right { int answer = 1; };
int main() {
  Both obj;
  return obj.Left::Choice::answer + obj.Right::Choice::answer;
}

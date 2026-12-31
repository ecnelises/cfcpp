/* cf-test
purpose = "A class qualifier can select the enumeration of one base even if a different base uses the same name."
clauses = ["expr.ref", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Left { enum Choice { answer = 42 }; };
struct Right { enum Choice { answer = 0 }; };
struct Both : Left, Right { int answer = 1; };
int main() {
  Both obj;
  return int(obj.Left::Choice::answer) + int(obj.Right::Choice::answer);
}

/* cf-test
purpose = "An unrelated enum cannot introduce an enumerator into the receiver's class."
clauses = ["expr.ref", "dcl.enum"]
mode = "diagnose"
code = "E.lookup.member"
*/
enum Kind { answer = 42 };
struct Model { enum Other { answer = 0 }; };
int main() {
  Model m;
  return m.Kind::answer; // cf-fail
}

/* cf-test
purpose = "A scoped enumerator does not itself inhabit its enum's enclosing class."
clauses = ["expr.ref", "dcl.enum"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct A { enum class Value { answer = 42 }; };
int main() {
  A a;
  return int(a.Value::answer); // cf-fail
}

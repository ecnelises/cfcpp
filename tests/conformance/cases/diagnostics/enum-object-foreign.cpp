/* cf-test
purpose = "An alias of another class's enumeration does not make that class a base."
clauses = ["expr.ref", "dcl.typedef"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct Base { enum Value { answer = 42 }; };
struct Model { using Choice = Base::Value; };
int main() {
  Model m;
  return m.Choice::answer; // cf-fail
}

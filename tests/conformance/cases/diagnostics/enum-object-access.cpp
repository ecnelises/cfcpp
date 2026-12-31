/* cf-test
purpose = "An object expression cannot reach an inherited enumerator across a private base."
clauses = ["expr.ref", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base { enum Kind { value = 42 }; };
struct Model : private Base {};
int main() {
  Model m;
  return m.Kind::value; // cf-fail
}

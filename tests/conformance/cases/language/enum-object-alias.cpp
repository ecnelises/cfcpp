/* cf-test
purpose = "Resolve an enum alias and preserve the identity of the inherited enumerator when a field hides its name."
clauses = ["expr.ref", "dcl.typedef"]
mode = "run"
result = 42
*/
struct Base { enum Kind { result = 42 }; };
using Alias = Base::Kind;
struct Model : Base { int result = 0; };
int main() {
  Model m;
  return m.Alias::result;
}

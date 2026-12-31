/* cf-test
purpose = "An iteration variable cannot supply its own range expression."
clauses = ["temp.res", "basic.scope.pdecl", "stmt.ranged"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Model { using Element = int; };
template<class T> int f(T) {
  for (const Model::Element &x :
       x) { // cf-fail
    return x;
  }
  return 0;
}
int main() { return 42; }

/* cf-test
purpose = "End the scope of a qualified control declaration after its controlled statement."
clauses = ["temp.res", "basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Model { using Type = int; };
template<class T> int f(T x) {
  if (Model::Type *p = &x) return *p;
  return *p; // cf-fail
}
int main() { return 42; }

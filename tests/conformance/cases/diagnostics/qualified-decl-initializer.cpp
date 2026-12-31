/* cf-test
purpose = "Keep checking a non-dependent initializer after a class-qualified pointer declarator."
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Model { using Type = int; };
template<class T> int f() {
  Model::Type *p =
    missing; // cf-fail
  return *p;
}
int main() { return 42; }

/* cf-test
purpose = "Resolve a type introduced by the importer in the global class template definition."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_lookup.cppm"]
mode = "run"
result = 42
*/
import attach_global_lookup;
struct B {
  int v;
};
template<class U> struct A {
  B b;
  U u;
};
int main() {
  A<int> a{{40}, 2};
  return a.b.v + a.u;
}

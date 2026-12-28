/* cf-test
purpose = "Merge global aliases in the same target namespace across a module import."
clauses = ["module.unit", "basic.link", "temp.alias"]
units = ["units/attach_global_namespace_alias.cppm"]
mode = "run"
result = 42
*/
import attach_global_namespace_alias;
namespace n {
template<class U> using X = U *;
}
int main() {
  int x = 42;
  n::X<int> p = &x;
  return *p;
}

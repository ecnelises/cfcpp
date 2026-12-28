/* cf-test
purpose = "Retain a dependent default while completing the global primary template."
clauses = ["module.unit", "basic.link", "temp.param"]
units = ["units/attach_global_dependent_default.cppm"]
mode = "run"
result = 42
*/
import attach_global_dependent_default;
template<class V, class W> struct Both {
  V x;
  W y;
};
int main() {
  Both<int> b{20, 22};
  return b.x + b.y;
}

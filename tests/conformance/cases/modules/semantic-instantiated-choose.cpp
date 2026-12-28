/* cf-test
purpose = "Preserve partial ordering when the module has explicitly instantiated another overload."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_choose.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_choose;
int main() {
  int n = 20;
  return rank(n) + rank(&n);
}

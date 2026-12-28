/* cf-test
purpose = "Instantiate a constexpr function on both sides of an import."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_constexpr.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_constexpr;
int main() {
  static_assert(twice(10) == 20);
  return twice(21);
}

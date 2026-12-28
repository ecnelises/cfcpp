/* cf-test
purpose = "Evaluate the imported inline call to a constant specialization both statically and at run time."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_constexpr.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_constexpr;
int main() {
  static_assert(f(40) == 42);
  return f(40);
}

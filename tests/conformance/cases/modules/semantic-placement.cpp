/* cf-test
purpose = "A throwing constructor selects the matching class placement deallocation function after import."
clauses = ["module.interface", "expr.new", "except.ctor"]
units = ["units/semantic_placement.cppm"]
mode = "run"
result = 42
*/
import semantic_placement;
int main() {
  try {
    new (21) Item;
  } catch (int) {
    return state();
  }
  return 2;
}

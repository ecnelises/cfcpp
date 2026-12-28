/* cf-test
purpose = "Substitute a static data member into an alias array bound."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_bound;
int main() { return sizeof(Form<int>) == 4 * sizeof(int) ? 42 : 1; }

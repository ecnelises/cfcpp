/* cf-test
purpose = "Resolve a typed null default and an object address through a dependent pointer type."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_value_pointer;
constexpr int x = 1;
static_assert(empty<int> && !empty<int, &x>);
int main() { return 42; }

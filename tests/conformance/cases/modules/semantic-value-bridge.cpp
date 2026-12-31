/* cf-test
purpose = "Instantiate a variable template through a re-export and a second provider definition."
clauses = ["module.interface", "module.import", "module.reach"]
units = ["units/semantic_value_id.cppm", "units/semantic_value_bridge.cppm"]
mode = "run"
result = 42
*/
import semantic_value_bridge;
static_assert(via_bridge<int>() == 31);
static_assert(via_bridge<char>() == 25);
int main() { return via_bridge<int>() + width<int, 10>; }

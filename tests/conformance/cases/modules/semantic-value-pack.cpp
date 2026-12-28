/* cf-test
purpose = "Substitute the element type of empty and populated constant parameter packs."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_value_pack;
static_assert(sum<int> == 0 && sum<int, 2, 40> == 42);
int main() { return sum<int, 2, 40>; }

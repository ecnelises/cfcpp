/* cf-test
purpose = "Initialize a typed range declaration and a loop control object from the imported type pattern."
clauses = ["module.import", "stmt.ranged", "stmt.for", "temp.inst"]
units = ["units/semantic_block_range.cppm"]
mode = "run"
result = 42
*/
import semantic_block_range;
static_assert(advance(40) == 2);
int main() {
  Item<int> items[] = {{30}, {10}};
  return accumulate(items) + advance(40);
}

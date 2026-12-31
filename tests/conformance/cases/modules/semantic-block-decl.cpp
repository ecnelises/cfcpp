/* cf-test
purpose = "Preserve the referenced local and value category in a decltype specifier, including a block alias."
clauses = ["module.import", "dcl.type.decltype", "temp.inst"]
units = ["units/semantic_block_decl.cppm"]
mode = "run"
result = 42
*/
import semantic_block_decl;
struct Input { using number = long; int value; };
static_assert(augment(40) == 42);
static_assert(convert(Input{40}) == 42);
int main() { return augment(17) + convert(Input{21}); }

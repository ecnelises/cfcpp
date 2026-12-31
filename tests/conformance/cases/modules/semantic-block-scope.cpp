/* cf-test
purpose = "Substitute aliases in selected branches only and check unused dependent type-ids."
clauses = ["module.import", "stmt.if", "dcl.typedef", "temp.inst"]
units = ["units/semantic_block_scope.cppm"]
mode = "run"
result = 42
*/
import semantic_block_scope;
struct LongInput { using number = int; int value, extra; };
static_assert(select(40) == 42);
static_assert(select(LongInput{40, 3}) == 42);
static_assert(require_number(LongInput{40, 1}) == 42);
int main() { return select(18) + require_number(LongInput{20, 1}); }

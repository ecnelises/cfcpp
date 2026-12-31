/* cf-test
purpose = "Keep nested and designated initializer lists in functional conversions through dependent class and member types."
clauses = ["module.import", "expr.type.conv", "dcl.init.list"]
units = ["units/semantic_construct_list.cppm"]
mode = "run"
result = 42
*/
import semantic_construct_list;
struct Value { using number = int; int value; };
static_assert(total(40) == 42);
static_assert(named(40) == 42);
static_assert(nested(8) == 5);
int main() { return dependent(Value{40}); }

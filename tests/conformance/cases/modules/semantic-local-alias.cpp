/* cf-test
purpose = "Fail substitution in an alias that supplies a local parameter before checking the requirements."
clauses = ["expr.prim.req", "module.import", "temp.constr"]
units = ["units/semantic_local_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_local_alias;
struct Item { int value; };
struct Owner { using entry = Item; };
static_assert(Read<Owner> && !Read<Item> && !Read<int>);
int main() { return 42; }

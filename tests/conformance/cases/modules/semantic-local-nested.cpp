/* cf-test
purpose = "Separate a nested class template-id from the next local parameter and substitute both before checking member access."
clauses = ["expr.prim.req", "module.import", "temp.constr"]
units = ["units/semantic_local_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_local_nested;
struct Empty {};
static_assert(Deep<int> && !Deep<Empty>);
int main() { return 42; }

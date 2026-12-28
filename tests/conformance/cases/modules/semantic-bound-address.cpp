/* cf-test
purpose = "Reconstruct a typed null from earlier arguments of the primary template."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_address.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_address;
static_assert(A::ok);
int main() { return 42; }

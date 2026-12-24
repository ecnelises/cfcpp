/* cf-test
purpose = "A scoped enumerator has its own reflection"
clauses = ["expr.reflect", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
enum class E { one = 42 };
static_assert(^^E::one != ^^E);
int main() { return int([:^^E::one:]); }

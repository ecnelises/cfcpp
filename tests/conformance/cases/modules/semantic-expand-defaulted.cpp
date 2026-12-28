/* cf-test
purpose = "Share the argument binder for omitted defaults and a following pack in a class specialization."
clauses = ["temp.variadic", "module.import", "temp.alias"]
units = ["units/semantic_expand_defaulted.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_defaulted;
static_assert(sizeof(Empty<void>) == sizeof(int));
static_assert(sizeof(Prefix<>) == 1 && Prefix<>::size == 0);
int main() { return Prefix<int, double>::size + 40; }

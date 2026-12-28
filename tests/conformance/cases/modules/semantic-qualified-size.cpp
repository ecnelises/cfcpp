/* cf-test
purpose = "Read a static member through an expanded class template argument list, including an empty pack."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_size.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_size;
static_assert(count<>() == 0);
int main() { return 40 + count<int, char>(); }

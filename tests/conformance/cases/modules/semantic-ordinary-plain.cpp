/* cf-test
purpose = "Keep ordinary, inline and constexpr function templates distinct in a module."
clauses = ["module.reach", "temp.inst", "temp.fct.spec"]
units = ["units/semantic_ordinary_plain.cppm"]
mode = "run"
result = 42
*/
import semantic_ordinary_plain;
static_assert(keep(1) == 1);
int main() { return chain(41); }

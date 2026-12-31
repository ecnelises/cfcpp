/* cf-test
purpose = "Preserve specialization selection, dependent default arguments and object identity of imported variable templates."
clauses = ["module.interface", "temp.spec.partial", "temp.expl.spec", "temp.param"]
units = ["units/semantic_value_id.cppm"]
mode = "run"
result = 42
[cxx20]
clauses = ["module.interface", "temp.class.spec", "temp.expl.spec", "temp.param"]
*/
import semantic_value_id;
static_assert(doubled<int> == 10);
static_assert(select_width<int>() == 24);
static_assert(select_width<char>() == 52);
static_assert(from_argument(1) == 15);
static_assert(read_width<char>() == 2);
static_assert(Saved<int>::value == 5);
int main() { return select_width<char>() - doubled<int>; }

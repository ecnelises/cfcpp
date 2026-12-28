/* cf-test
purpose = "Retain the provider binding of a qualified variable template specialization."
clauses = ["temp.expl.spec", "temp.type", "module.import"]
units = ["units/semantic_variable_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_variable_argument;
static_assert(lib::score<double, 42> == 2);
int main() { return lib::score<int, 42> + lib::score<int, 42u>; }

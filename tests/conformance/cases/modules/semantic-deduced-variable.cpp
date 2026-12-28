/* cf-test
purpose = "Use a specialization only for the matching deduced integer type after import."
clauses = ["temp.expl.spec", "temp.type", "module.import"]
units = ["units/semantic_deduced_variable.cppm"]
mode = "run"
result = 42
*/
import semantic_deduced_variable;
static_assert(score<42> + score<42u> == 42);
int main() { return score<42> + score<42u>; }

/* cf-test
purpose = "Preserve two exported variable specializations with equal bits and different types."
clauses = ["temp.expl.spec", "temp.type", "module.import"]
units = ["units/semantic_deduced_variables.cppm"]
mode = "run"
result = 42
*/
import semantic_deduced_variables;
static_assert(score<42L> == 1);
int main() { return score<42u> + score<42>; }

/* cf-test
purpose = "Retire an internal name without losing a previously computed value or a permitted constant substitution."
clauses = ["module.import", "module.unit", "basic.link"]
mode = "run"
result = 42
units = ["units/local_value.cppm"]
*/
import local_value;
static_assert(base == 40);
int main() { return compute(base); }

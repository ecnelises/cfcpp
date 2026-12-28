/* cf-test
purpose = "Keep reference identities of two exported variables in a specialized variable template."
clauses = ["temp.expl.spec", "temp.type", "module.import"]
units = ["units/semantic_variable_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_variable_reference;
int main() { return score<left> + score<right>; }

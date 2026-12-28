/* cf-test
purpose = "Use a variable specialization whose primary declares a dependent constant."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_variable.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_variable;
int main() { return score<int, 2> + score<unsigned, 2>; }

/* cf-test
purpose = "A later type default can reuse a fully bound array."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_chain;
int main() { return choose(0); }

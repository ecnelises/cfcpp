/* cf-test
purpose = "Merge an earlier default function argument into a module template definition."
clauses = ["temp.deduct", "module.reach", "dcl.fct.default"]
units = ["units/semantic_parameter_prior_default.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_prior_default;
int main() { return give(40); }

/* cf-test
purpose = "Include both the partition overload and the later exported overload when the using-declaration follows both."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_after_exp_0.cppm","units/semantic_part_using_after_exp.cppm"]
*/
import semantic_part_using_after_exp;

int main() { return f(10.0); }

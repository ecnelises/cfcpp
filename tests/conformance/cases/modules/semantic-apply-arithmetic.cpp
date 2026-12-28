/* cf-test
purpose = "Evaluate the arithmetic expression of each expanded constant argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_arithmetic.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_arithmetic;
int main() { return test<1, 2>(); }

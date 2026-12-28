/* cf-test
purpose = "Deduce a type list through a pointer to a cv-qualified specialization."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_qual.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_qual;
int main() { return f((const volatile List<int, short> *)nullptr); }

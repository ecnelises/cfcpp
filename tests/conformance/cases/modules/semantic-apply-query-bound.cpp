/* cf-test
purpose = "The only pack use in a type argument can be inside a size query in an array bound."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_query_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_query_bound;
int main() { return test<int, short>(); }

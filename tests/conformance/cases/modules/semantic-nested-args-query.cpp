/* cf-test
purpose = "Preserve a pack size query as one argument before a type expansion."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_query.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_query;
int main() { return f<int, short>(List<Seq<2>, int, short>{}); }

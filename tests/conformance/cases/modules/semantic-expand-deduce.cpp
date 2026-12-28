/* cf-test
purpose = "Infer function template arguments from a type transformed by an imported alias pack."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type", "module.reach"]
units = ["units/semantic_expand_deduce.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_deduce;
template<class... Us> int count(Pointers<Us...>) { return sizeof...(Us); }
int main() { return 40 + count(List<int *, char *>{}); }

/* cf-test
purpose = "A new constant queries an alias whose argument is an earlier constant."
clauses = ["module.import", "class.static.data", "temp.arg.nontype", "expr.sizeof"]
units = ["units/semantic_class_binding_argument_query.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_argument_query;
int main() { return X<int>::n + 36; }

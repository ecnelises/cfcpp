/* cf-test
purpose = "Explicit template arguments determine the size of a preceding function parameter pack."
clauses = ["module.import", "dcl.fct.default", "temp.variadic"]
units = ["units/semantic_class_binding_free_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_free_pack;
int main() { return f<int, int>(1, 2); }

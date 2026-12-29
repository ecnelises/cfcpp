/* cf-test
purpose = "A size query inspects a subscript on a decayed array parameter without reading its contents."
clauses = ["module.import", "dcl.fct.default", "expr.sizeof"]
units = ["units/semantic_class_binding_free_array.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_free_array;
int main() {
  int t[1];
  return f(t);
}

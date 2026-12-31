/* cf-test
purpose = "Use a hidden module object in a default without doing lookup in the importer."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_hidden_ptr_0.cppm","units/semantic_part_hidden_ptr.cppm"]
*/
import semantic_part_hidden_ptr;

int main() {
  int v = 7;
  return step();
}

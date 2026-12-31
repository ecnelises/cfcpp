/* cf-test
purpose = "Reconstruct a pointer member initialized from a string literal."
clauses = ["module.unit", "module.import", "class.base.init", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_part_str_field_0.cppm","units/semantic_part_str_field.cppm"]
*/
import semantic_part_str_field;

int main() {
  Str s{};
  return s.p[0];
}

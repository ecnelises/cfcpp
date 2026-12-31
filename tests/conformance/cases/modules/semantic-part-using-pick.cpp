/* cf-test
purpose = "Select the address of the right overload after exporting a using-declaration."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_pick_0.cppm","units/semantic_part_using_pick.cppm"]
*/
import semantic_part_using_pick;

int main() {
  int (*p)(int) = f;
  return p(40);
}

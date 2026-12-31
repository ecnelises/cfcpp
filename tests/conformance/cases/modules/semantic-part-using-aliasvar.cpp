/* cf-test
purpose = "Read and modify a single object through both original and introduced names."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_aliasvar_0.cppm","units/semantic_part_using_aliasvar.cppm"]
*/
import semantic_part_using_aliasvar;

int main() {
  x += 2;
  return N::x;
}

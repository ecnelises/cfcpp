/* cf-test
purpose = "A second using-declaration introduces a later specialization pattern only for later calls."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_both.cppm"]
mode = "run"
result = 42
*/
import semantic_using_both;
int main() {
  int x = 1;
  return API::run(&x);
}

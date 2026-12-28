/* cf-test
purpose = "An exported using-declaration does not acquire later function templates."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_template.cppm"]
mode = "run"
result = 42
*/
import semantic_using_template;
int main() {
  int x = 0;
  return API::pick(&x);
}

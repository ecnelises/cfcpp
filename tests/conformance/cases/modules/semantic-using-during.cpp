/* cf-test
purpose = "A later overload in the target namespace stays hidden even before the template definition."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_during.cppm"]
mode = "run"
result = 42
*/
import semantic_using_during;
int main() {
  int x = 1;
  return API::run(x);
}

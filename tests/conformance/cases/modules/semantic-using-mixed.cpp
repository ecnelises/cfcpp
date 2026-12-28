/* cf-test
purpose = "Rebind ordinary functions and function templates from the same using-declaration."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_mixed.cppm"]
mode = "run"
result = 42
*/
import semantic_using_mixed;
int main() {
  int x = 0;
  return API::run(&x) + API::run(1) - 42;
}

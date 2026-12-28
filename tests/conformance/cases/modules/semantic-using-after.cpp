/* cf-test
purpose = "A function template added after a using-declaration stays out of the introduced set."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_after.cppm"]
mode = "run"
result = 42
*/
import semantic_using_after;
int main() {
  int x = 1;
  return API::run(&x);
}

/* cf-test
purpose = "Re-export a fixed overload set through nested using-declarations."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_earlynested.cppm"]
mode = "run"
result = 42
*/
import semantic_using_earlynested;
int main() {
  int x = 1;
  return C::pick(1);
}

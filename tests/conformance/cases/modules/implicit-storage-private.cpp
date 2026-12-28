/* cf-test
purpose = "Allocate and delete a scalar in an importer without the provider's private allocation header."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_private.cppm"]
mode = "run"
result = 42
*/
import implicit_storage_private;
int main() {
  int *p = new int(42);
  int n = *p;
  delete p;
  return n;
}

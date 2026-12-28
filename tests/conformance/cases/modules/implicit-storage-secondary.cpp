/* cf-test
purpose = "Delete a module object through a secondary base when only its client includes the allocation header."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_secondary.cppm"]
mode = "run"
result = 42
*/
#include <new>
import implicit_storage_secondary;
int main() {
  B *p = new D;
  int n = p->run();
  delete p;
  return n;
}

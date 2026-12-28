/* cf-test
purpose = "Keep implicit aligned deallocation available to the provider of an over-aligned virtual class."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_aligned.cppm"]
mode = "run"
result = 42
*/
#include <new>
import implicit_storage_aligned;
int main() {
  D *p = new D;
  int n = p->n;
  delete p;
  return n;
}

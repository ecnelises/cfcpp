/* cf-test
purpose = "Emit an implicit global deleting destructor in a module imported after the allocation header."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_scalar.cppm"]
mode = "run"
result = 42
*/
#include <new>
import implicit_storage_scalar;
int main() {
  B b;
  return b.run();
}

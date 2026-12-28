/* cf-test
purpose = "Destroy an array of polymorphic objects through the global deallocator after importing the class."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_array.cppm"]
mode = "run"
result = 42
*/
#include <new>
import implicit_storage_array;
int main() {
  auto p = new B[2];
  int n = p[0].n + p[1].n;
  delete[] p;
  return n;
}

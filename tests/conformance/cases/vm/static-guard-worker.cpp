/* cf-test
purpose = "Detect recursion into a static on the initializing worker."
clauses = ["stmt.dcl"]
mode = "vm-ub"
code = "E.vm.ub.recursive-init"
*/
#include <thread>
int read();
int init() { return read(); }
int read() {
  static int n = init(); // cf-fail

  return n;
}
int main() {
  std::thread t(read);
  t.join();
}

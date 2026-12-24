/* cf-test
purpose = "Fail when initialization joins the thread that waits for its completion."
clauses = ["stmt.dcl"]
mode = "vm-policy"
code = "E.vm.deadlock"
*/
#include <thread>
int read();
int init() {
  std::thread t([] { read(); });
  t.join();
  return 42;
}
int read() {
  static int n = init(); // cf-fail

  return n;
}
int main() { return read(); }

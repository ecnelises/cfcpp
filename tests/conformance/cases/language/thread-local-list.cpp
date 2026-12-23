/* cf-test
purpose = "An initializer list retains its backing array on later calls in the same thread."
clauses = ["basic.stc.thread", "dcl.init.list", "stmt.dcl"]
mode = "run"
result = 42
hosted = true
*/
#include <initializer_list>
int f(int n) {
  thread_local auto list = {n, n + 1};
  return *list.begin() + *(list.begin() + 1);
}
int main() {
  int a = f(10);
  return a + f(2);
}

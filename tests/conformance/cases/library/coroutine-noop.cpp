/* cf-test
purpose = "Retain the promise and address when resuming or destroying the no-op coroutine."
clauses = ["coroutine.noop.coroutine","coroutine.handle.noop.resumption"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
int main() {
  auto n = std::noop_coroutine();
  auto a = n.address();
  n();
  n.resume();
  n.destroy();
  auto p = &n.promise();
  std::coroutine_handle<> h = n;
  h();
  h.resume();
  h.destroy();
  return a && n && !n.done() && !h.done() && h.address() == a &&
                 p == &n.promise()
             ? 42
             : 1;
}

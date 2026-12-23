/* cf-test
purpose = "Erase a handle referring to a nested promise type."
clauses = ["coroutine.handle"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct R {
  struct promise_type {
    int answer;
  };
};
int main() {
  std::coroutine_handle<R::promise_type> p;
  std::coroutine_handle<> v = p;
  return !v ? 42 : 1;
}

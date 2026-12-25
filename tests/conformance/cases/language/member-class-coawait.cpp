/* cf-test
purpose = "Complete the operand of co_await before looking for its member operator."
clauses = ["temp.inst", "expr.await"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
int answer;
template<class T> struct Source {
  struct Read {
    bool await_ready() { return true; }
    void await_suspend(std::coroutine_handle<>) {}
    int await_resume() { return 42; }
  };
  struct Input {
    Read operator co_await() { return {}; }
  };
};
using Read = Source<int>::Input;
Read &read();
struct Task {
  struct promise_type {
    Task get_return_object() { return {}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_never final_suspend() noexcept { return {}; }
    void return_value(int x) { answer = x; }
    void unhandled_exception() {}
  };
};
Task f() { co_return co_await read(); }
Read &read() { static Read value; return value; }
int main() { f(); return answer; }

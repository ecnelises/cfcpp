/* cf-test
purpose = "Instantiating coroutine_traits can name a nested promise without yet forming its body."
clauses = ["temp.inst", "dcl.fct.def.coroutine"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
int answer;
template<class T> struct Task {
  struct promise_type {
    Task get_return_object() { return {}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_never final_suspend() noexcept { return {}; }
    void return_value(T x) { answer = x; }
    void unhandled_exception() {}
  };
};
Task<int> f() { co_return 42; }
int main() { f(); return answer; }

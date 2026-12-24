#pragma once
#include <coroutine>
#include <execution>
struct Task {
  struct promise_type : std::execution::with_awaitable_senders<promise_type> {
    int value = 0;
    Task get_return_object() noexcept {
      return Task{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int n) noexcept { value = n; }
    void unhandled_exception() noexcept { value = -1; }
  };
  std::coroutine_handle<promise_type> h;
  ~Task() { h.destroy(); }
  int result() const { return h.promise().value; }
};

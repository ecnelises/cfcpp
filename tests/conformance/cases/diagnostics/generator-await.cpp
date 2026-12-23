/* cf-test
purpose = "Disallow direct co_await in a generator coroutine."
clauses = ["coro.generator.promise"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  co_await std::suspend_never{}; // cf-fail
  co_yield 1;
}

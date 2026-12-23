/* cf-test
purpose = "Check ownership, callback constraints and the exception specifications of shared and in-place types."
clauses = ["stopcallback.cons", "stoptoken", "stopsource", "stopcallback.inplace", "thread.jthread.class"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <stop_token>
#include <thread>
struct X {
  void operator()() && {}
};
using S = std::stop_source;
using T = std::stop_token;
using C = std::stop_callback<X>;
static_assert(std::is_nothrow_copy_constructible_v<T>);
static_assert(std::is_nothrow_move_constructible_v<T>);
static_assert(std::is_nothrow_move_assignable_v<T>);
static_assert(std::is_nothrow_copy_assignable_v<S>);
static_assert(std::is_nothrow_copy_constructible_v<S>);
static_assert(std::is_nothrow_constructible_v<C, T, X>);
static_assert(!std::is_move_constructible_v<C>);
static_assert(!std::is_copy_constructible_v<C>);
static_assert(!std::is_constructible_v<C, T, int>);
static_assert(!std::is_move_constructible_v<std::inplace_stop_source>);
static_assert(std::is_same_v<std::thread::id, std::jthread::id>);
static_assert(std::is_nothrow_move_constructible_v<std::jthread>);
int main() { return 42; }

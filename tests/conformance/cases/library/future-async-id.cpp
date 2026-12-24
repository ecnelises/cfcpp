/* cf-test
purpose = "Observe a distinct thread identity under the asynchronous policy."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <thread>
int main() {
  auto me = std::this_thread::get_id();
  auto f = std::async(std::launch::async, [me] {
    return std::this_thread::get_id() != me ? 42 : 0;
  });
  return f.get();
}

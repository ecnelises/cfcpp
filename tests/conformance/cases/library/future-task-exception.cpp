/* cf-test
purpose = "Store a callable exception and rethrow it when retrieving the result."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  std::packaged_task<int(int)> task([](int n) -> int { throw n; });
  auto f = task.get_future();
  task(42);
  try {
    f.get();
  } catch (int n) {
    return n;
  }
  return 1;
}

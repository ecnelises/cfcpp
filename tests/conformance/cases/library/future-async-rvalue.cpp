/* cf-test
purpose = "Invoke the stored deferred callable as an rvalue."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <memory>
struct Job {
  std::unique_ptr<int> p;
  int operator()(int n) && { return *p + n; }
};
int main() {
  auto f = std::async(std::launch::deferred, Job{std::make_unique<int>(2)}, 40);
  return f.get();
}

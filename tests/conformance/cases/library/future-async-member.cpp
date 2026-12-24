/* cf-test
purpose = "Return a member function reference through a deferred invocation."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <future>
struct Item {
  int n;
  int &value() { return n; }
};
int main() {
  Item item{0};
  auto f = std::async(std::launch::deferred, &Item::value, std::ref(item));
  f.get() = 42;
  return item.n;
}

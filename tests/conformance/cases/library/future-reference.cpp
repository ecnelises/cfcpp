/* cf-test
purpose = "Share the original object through a reference promise."
clauses = ["futures.promise", "futures.shared.future"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  int n = 0;
  std::promise<int &> p;
  auto f = p.get_future();
  p.set_value(n);
  auto s = f.share();
  s.get() = 42;
  return n;
}

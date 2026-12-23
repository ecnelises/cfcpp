/* cf-test
purpose = "Failure to initialize the callback preserves other registrations and propagates the exception."
clauses = ["stopcallback.cons", "except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
struct Bad {
  explicit Bad(int n) { throw n; }
  void operator()() {}
};
int main() {
  std::stop_source s;
  auto t = s.get_token();
  int x = 0;
  std::stop_callback a(t, [&] { x += 21; });
  try {
    std::stop_callback<Bad> b(t, 21);
  } catch (int e) {
    x = e;
  }
  s.request_stop();
  return x;
}

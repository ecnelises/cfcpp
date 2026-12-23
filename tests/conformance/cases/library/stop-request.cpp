/* cf-test
purpose = "Call registered callbacks once and invoke later registrations synchronously."
clauses = ["stopsource.mem", "stopcallback.cons", "stoptoken.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
int main() {
  std::stop_source s;
  auto t = s.get_token();
  if (!t.stop_possible() || t.stop_requested())
    return 1;
  int a = 0;
  std::stop_callback c(t, [&] { a += 22; });
  if (!s.request_stop() || s.request_stop() || !t.stop_requested())
    return 2;
  std::stop_callback d(t, [&] { a += 20; });
  return a;
}

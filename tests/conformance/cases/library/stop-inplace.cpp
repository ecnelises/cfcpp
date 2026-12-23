/* cf-test
purpose = "In-place tokens bind callback storage to a single source without allocating shared state."
clauses = ["stoptoken.inplace", "stopsource.inplace", "stopcallback.inplace"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <stop_token>
int main() {
  std::inplace_stop_source src;
  auto t = src.get_token();
  if (!t.stop_possible() || t.stop_requested())
    return 1;
  int a = 0;
  std::inplace_stop_callback c(t, [&] { a += 22; });
  if (!src.request_stop() || src.request_stop() || !t.stop_requested())
    return 2;
  auto f = [&] { a += 20; };
  std::stop_callback_for_t<decltype(t), decltype(f)> d(t, f);
  return a;
}

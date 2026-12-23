/* cf-test
purpose = "A nested registration executes immediately and neither it nor the first callback repeats the request."
clauses = ["stopcallback.cons", "stopsource.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
int main() {
  std::stop_source source;
  int n = 0;
  auto tok = source.get_token();
  std::stop_callback c(tok, [&] {
    if (!source.request_stop() && tok.stop_requested())
      n = 13;
    std::stop_callback x(tok, [&] { n += 29; });
  });
  if (!source.request_stop())
    return 1;
  return n;
}

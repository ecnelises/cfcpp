/* cf-test
purpose = "Callback execution can release the final source while the request is active."
clauses = ["stopsource.mem", "stopcallback.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
int main() {
  int n = 0;
  auto *s = new std::stop_source;
  auto tok = s->get_token();
  std::stop_callback a(tok, [&] { n += 22; });
  std::stop_callback b(tok, [&] {
    delete s;
    n += 20;
  });
  if (!s->request_stop() || !tok.stop_requested())
    return 1;
  return n;
}

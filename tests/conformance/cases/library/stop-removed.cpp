/* cf-test
purpose = "Remove callbacks in the middle and at both ends before the first request."
clauses = ["stopcallback.cons", "stopsource.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
struct Add {
  int *p;
  int k;
  void operator()() { *p += k; }
};
int main() {
  std::stop_source source;
  auto tok = source.get_token();
  int n = 0;
  using C = std::stop_callback<Add>;
  auto *a = new C(tok, Add{&n, 1});
  C b(tok, Add{&n, 12});
  auto *c = new C(tok, Add{&n, 2});
  C d(tok, Add{&n, 30});
  {
    C e(tok, Add{&n, 3});
    delete c;
  }
  delete a;
  source.request_stop();
  return n;
}

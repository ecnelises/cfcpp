/* cf-test
purpose = "Preserve lvalue invocation for a callback stored as a reference."
clauses = ["stopcallback.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
struct C {
  int *p;
  void operator()() & { *p = 42; }
};
int main() {
  int n = 0;
  std::stop_source s;
  C c{&n};
  std::stop_callback<C &> cb(s.get_token(), c);
  s.request_stop();
  return n;
}

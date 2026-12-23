/* cf-test
purpose = "Prefer the overload accepting a token when both invocation forms are available."
clauses = ["thread.jthread.cons", "thread.jthread.stop"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>
struct Work {
  int *n;
  void operator()(int k) && { *n = 1; }
  void operator()(std::stop_token tok, int k) && {
    *n = tok.stop_possible() ? k : 0;
  }
};
int main() {
  int n = 0;
  std::jthread a(Work{&n}, 42);
  a.join();
  return n;
}

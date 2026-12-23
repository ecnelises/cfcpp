/* cf-test
purpose = "A callback can destroy its own registration without waiting for itself."
clauses = ["stopcallback.cons", "stopsource.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
int n;
struct Call {
  void operator()() &&;
};
std::stop_callback<Call> *cb;
void Call::operator()() && {
  delete cb;
  n = 42;
}
int main() {
  std::stop_source s;
  cb = new std::stop_callback<Call>(s.get_token(), Call{});
  if (!s.request_stop())
    return 1;
  return n;
}

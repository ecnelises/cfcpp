/* cf-test
purpose = "Allow self-removal with in-place callback storage without thread services"
clauses = ["stopcallback.inplace", "stopsource.inplace"]
mode = "run"
result = 42
years = [26]
*/
#include <optional>
#include <stop_token>
struct Call {
  int *value;
  void operator()() &&;
};
std::optional<std::inplace_stop_callback<Call>> entry;
void Call::operator()() && {
  int *p = value;
  entry.reset();
  *p = 42;
}
int main() {
  int n = 0;
  std::inplace_stop_source src;
  entry.emplace(src.get_token(), Call{&n});
  src.request_stop();
  return entry ? 1 : n;
}

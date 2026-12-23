/* cf-test
purpose = "A token obtained from a const in-place source permits callback registration and removal."
clauses = ["stopsource.inplace.mem", "stopcallback.inplace.cons"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <stop_token>
const std::inplace_stop_source source;
int main() {
  int result = 42;
  {
    std::inplace_stop_callback cb(source.get_token(), [&] { result = 0; });
  }
  return result;
}

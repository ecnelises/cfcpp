/* cf-test
purpose = "A default stream failure is a system error reporting a stream code."
clauses = ["ios.failure"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  try {
    throw std::ios_base::failure(std::string("read"));
  } catch (const std::system_error &e) {
    return e.code() == std::io_errc::stream ? 42 : 0;
  }
  return 1;
}

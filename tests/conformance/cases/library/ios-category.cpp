/* cf-test
purpose = "Convert the stream error enumeration to the iostream error category."
clauses = ["error.reporting"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::error_code ec = std::io_errc::stream;
  auto d = std::make_error_condition(std::io_errc::stream);
  return &ec.category() == &std::iostream_category() && ec.value() == 1 &&
                 ec == d
             ? 42
             : 1;
}

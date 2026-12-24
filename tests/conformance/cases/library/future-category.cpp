/* cf-test
purpose = "Compare a future error with its code and default condition."
clauses = ["futures.errors", "futures.future.error"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <future>
int main() {
  std::error_code code = std::future_errc::no_state;
  std::future_error e(std::future_errc::no_state);
  return e.code() == code &&
                 code ==
                     std::make_error_condition(std::future_errc::no_state) &&
                 std::strcmp(e.code().category().name(), "future") == 0
             ? 42
             : 0;
}

/* cf-test
purpose = "Each standard error category has one address across translation units."
clauses = ["syserr.errcat.objects","dcl.inline"]
mode = "run"
result = 42
hosted = true
units = ["units/error-category.cc"]
*/
#include <system_error>
const std::error_category *other_system();
const std::error_category *other_generic();
std::error_code other_error();
int main() {
  if (other_system() != &std::system_category() ||
      other_generic() != &std::generic_category())
    return 1;
  return other_error() == std::make_error_code(std::errc::invalid_argument) ? 42
                                                                            : 2;
}

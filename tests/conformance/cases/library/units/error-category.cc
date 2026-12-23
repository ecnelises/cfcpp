#include <system_error>
const std::error_category *other_system() { return &std::system_category(); }
const std::error_category *other_generic() { return &std::generic_category(); }
std::error_code other_error() {
  return std::make_error_code(std::errc::invalid_argument);
}

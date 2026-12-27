/* cf-test
purpose = "The numeric value of a generic condition alone does not determine how a system code compares."
clauses = ["syserr.errcat.objects", "syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <system_error>
int main() {
  auto &generic = std::generic_category();
  auto &system = std::system_category();
  std::error_code c(EIO, generic);
  if (c != std::errc::io_error || c == std::errc::permission_denied)
    return 1;
  std::error_code s(EIO, system);
  if (s == c)
    return 2;
#ifdef _WIN32
  static_assert(EIO == 5);
  return s == std::errc::permission_denied && s != std::errc::io_error ? 42 : 3;
#else
  return s == std::errc::io_error && s != std::errc::permission_denied ? 42 : 3;
#endif
}

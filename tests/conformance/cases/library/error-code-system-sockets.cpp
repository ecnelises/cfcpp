/* cf-test
purpose = "Socket errors use the platform's system values while generic errors use errno."
clauses = ["syserr.errcat.objects", "syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <system_error>
int main() {
#ifdef _WIN32
  constexpr int used = 10048, reset = 10054, timeout = 10060, refused = 10061;
#else
  constexpr int used = EADDRINUSE, reset = ECONNRESET;
  constexpr int timeout = ETIMEDOUT, refused = ECONNREFUSED;
#endif
  auto &system = std::system_category();
  if (std::error_code(used, system) != std::errc::address_in_use ||
      std::error_code(reset, system) != std::errc::connection_reset ||
      std::error_code(timeout, system) != std::errc::timed_out ||
      std::error_code(refused, system) != std::errc::connection_refused)
    return 1;
  auto c = system.default_error_condition(refused);
  return c.value() == ECONNREFUSED && c.category() == std::generic_category()
             ? 42
             : 2;
}

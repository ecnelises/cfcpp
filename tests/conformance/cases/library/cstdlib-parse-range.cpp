/* cf-test
purpose = "Consume digits beyond the signed and unsigned limits before reporting overflow."
clauses = ["cstdlib.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <cstdlib>
int main() {
  char *end;
  errno = 0;
  long long v = std::strtoll("-9223372036854775808x", &end, 10);
  if (v != (-9223372036854775807LL - 1) || *end != 'x' || errno)
    return 1;
  if (std::strtoull("184467440737095516161234xx", &end, 10) !=
          18446744073709551615ULL ||
      *end != 'x' || errno != ERANGE)
    return 2;
  return std::strtod("  +0x1.5p5!", &end) == 42 && *end == '!' ? 42 : 3;
}

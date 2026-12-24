/* cf-test
purpose = "Read single and double precision, hexadecimal fractions and terminated exponents."
clauses = ["cstdlib.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <cstdlib>
int main() {
  char *p;
  if (std::strtof("0x.8p+2x", &p) != 2.0f || *p != 'x')
    return 1;
  if (std::strtod("-3.0e+?", &p) != -3.0 || *p != 'e')
    return 2;
  const char *none = " +-1";
  if (std::strtold(none, &p) != 0 || p != none)
    return 3;
  errno = 0;
  if (std::strtof("1e-1000z", &p) != 0 || *p != 'z' || errno != ERANGE)
    return 4;
  return int(std::atof("0042"));
}

/* cf-test
purpose = "Format an entire pair at a given width and commit only complete input."
clauses = ["complex.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
#include <iomanip>
#include <sstream>
int main() {
  std::complex<double> z(3, -2);
  std::stringstream s;
  s << std::setw(10) << std::setfill('_') << z;
  if (s.str() != "____(3,-2)")
    return 1;
  std::istringstream in("2 ( 3 ) ( 4 , -1 ) (4;5)");
  in >> z;
  if (z != 2.)
    return 2;
  in >> z;
  if (z != 3.)
    return 3;
  in >> z;
  if (z != std::complex<double>(4, -1))
    return 4;
  in >> z;
  if (!in.fail() || z != std::complex<double>(4, -1))
    return 5;
  std::wstringstream wide;
  wide << z;
  std::complex<double> copy;
  wide >> copy;
  return copy == z ? 42 : 6;
}

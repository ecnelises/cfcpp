/* cf-test
purpose = "Extract through the corresponding standard floating-point facet and insert through double."
clauses = ["stdfloat.syn", "istream.formatted.arithmetic", "ostream.inserters.arithmetic"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <limits>
#include <sstream>
#include <stdfloat>
int main() {
  std::istringstream is("1.00000005960464477539062500000001 -0.125 1e99");
  std::float32_t x{}, z{};
  std::float64_t y{};
  is >> x >> y;
  if (!is || x != 0x1.000002p0F32 || y != -0.125f64)
    return 1;
  is >> z;
  if (!is.fail() || z != std::numeric_limits<std::float32_t>::max())
    return 2;
  std::ostringstream os;
  os << 40.5f32 << ' ' << y;
  if (os.str() != "40.5 -0.125")
    return 3;
  std::wstringstream ws;
  ws << 21.F64 << L' ' << 21.F32;
  ws >> x >> y;
  return ws && x + y == 42 ? 42 : 4;
}

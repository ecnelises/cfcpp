/* cf-test
purpose = "Round-trip a partially used block and reject truncated engine input atomically."
clauses = ["rand.req.eng", "rand.adapt.disc", "rand.eng.sub"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <sstream>
int main() {
  std::ranlux48 a(42), b;
  a.discard(5);
  std::stringstream stream;
  stream.flags(std::ios_base::hex);
  stream.fill('*');
  stream << a;
  if (stream.flags() != std::ios_base::hex || stream.fill() != '*')
    return 1;
  stream >> b;
  if (stream.fail() || stream.flags() != std::ios_base::hex || a != b)
    return 2;
  std::istringstream truncated("1 2 3");
  truncated >> b;
  return truncated.fail() && a == b && a() == b() ? 42 : 3;
}

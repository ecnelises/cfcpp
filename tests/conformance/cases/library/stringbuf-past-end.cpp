/* cf-test
purpose = "Prevent integer overflow while rejecting a seek past end."
clauses = ["stringbuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
int main() {
  std::stringbuf b("abc");
  auto p = b.pubseekoff(std::numeric_limits<std::streamoff>::max(),
                        std::ios::end, std::ios::in);
  return p == std::streampos(-1) && b.sgetc() == 'a' ? 42 : 1;
}

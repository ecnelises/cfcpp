/* cf-test
purpose = "Seek backwards and grow the output past the old high mark."
clauses = ["ostringstream.members","stringbuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
#include <iomanip>
int main() {
  std::ostringstream s("Hello");
  s << 'Y';
  s.seekp(4);
  s << "ow";
  return s.view() == "Yellow" ? 42 : 1;
}

/* cf-test
purpose = "Expose an empty view when neither sequence is enabled."
clauses = ["stringbuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <limits>
#include <sstream>
#include <string>
#include <utility>
int main() {
  std::stringbuf b("abc", std::ios_base::openmode(0));
  return b.view().empty() && b.sgetc() == std::char_traits<char>::eof() ? 42
                                                                        : 1;
}

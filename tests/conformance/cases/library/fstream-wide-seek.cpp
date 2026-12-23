/* cf-test
purpose = "Reject nonzero character offsets in a variable-width external encoding."
clauses = ["filebuf.virtuals"]
mode = "run"
result = 42
hosted = true
profile = "wide-utf8"
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  {
    std::wofstream s("raw", std::ios::binary);
    s << L"abc";
  }
  std::wfilebuf b;
  b.open("raw", std::ios::in | std::ios::binary);
  auto p = b.pubseekoff(1, std::ios::beg);
  return p == std::wstreampos(-1) && b.sbumpc() == L'a' ? 42 : 1;
}

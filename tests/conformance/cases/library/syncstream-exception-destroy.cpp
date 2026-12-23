/* cf-test
purpose = "Suppress exceptions thrown by the final emission in the destructor."
clauses = ["syncstream.syncbuf.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
struct Bad : std::streambuf {
  std::streamsize xsputn(const char *, std::streamsize) override { throw 42; }
};
int main() {
  Bad b;
  {
    std::syncbuf s(&b);
    s.sputc('!');
  }
  return 42;
}

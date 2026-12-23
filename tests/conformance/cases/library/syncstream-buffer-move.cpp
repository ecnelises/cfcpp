/* cf-test
purpose = "Move a deferred flush and the pending sequence to a new buffer."
clauses = ["syncstream.syncbuf.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
struct Buffer : std::stringbuf {
  int n = 0;
  int sync() override {
    ++n;
    return 0;
  }
};
int main() {
  Buffer b;
  {
    std::syncbuf a(&b);
    a.sputn("42", 2);
    a.pubsync();
    std::syncbuf c(std::move(a));
    if (a.get_wrapped() != nullptr || c.get_wrapped() != &b || !b.str().empty())
      return 1;
  }
  return b.n == 1 && b.str() == "42" ? 42 : 2;
}

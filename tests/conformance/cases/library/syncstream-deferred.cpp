/* cf-test
purpose = "Record a deferred flush, enable emission on sync and disable it again."
clauses = ["syncstream.syncbuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::stringbuf b;
  std::syncbuf s(&b);
  s.sputn("42", 2);
  if (s.pubsync() || !b.str().empty())
    return 1;
  s.set_emit_on_sync(true);
  if (s.pubsync() || b.str() != "42")
    return 2;
  s.set_emit_on_sync(false);
  s.sputc('!');
  s.pubsync();
  return b.str() == "42" && s.emit() && b.str() == "42!" ? 42 : 3;
}

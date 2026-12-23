/* cf-test
purpose = "Report emission failure when the buffer has no wrapped destination."
clauses = ["syncstream.syncbuf.members","syncstream.syncbuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::syncbuf s;
  if (s.get_wrapped() || s.emit() || s.pubsync() != 0)
    return 1;
  s.set_emit_on_sync(true);
  return s.pubsync() == -1 ? 42 : 2;
}

/* cf-test
purpose = "Defer repeated flush requests and make one pubsync call per requested emit."
clauses = ["syncstream.syncbuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
struct Buffer : std::stringbuf {
  int count = 0;
  int sync() override {
    ++count;
    return 0;
  }
};
int main() {
  Buffer b;
  {
    std::osyncstream s(&b);
    s << "a" << std::flush << std::flush;
    if (b.count)
      return 1;
    s.emit();
    if (b.count != 1)
      return 2;
    s.emit();
    if (b.count != 1)
      return 3;
    s << "b" << std::endl;
  }
  return b.count == 2 && b.str() == "ab\n" ? 42 : 4;
}

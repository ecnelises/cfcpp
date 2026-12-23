/* cf-test
purpose = "Exchange pending character sequences together with their destinations."
clauses = ["syncstream.syncbuf.assign","syncstream.syncbuf.special"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::stringbuf a, b;
  std::syncbuf s(&a), t(&b);
  s.sputc('4');
  t.sputc('2');
  swap(s, t);
  if (t.get_wrapped() != &a || s.get_wrapped() != &b)
    return 1;
  t.sputc('2');
  s.sputc('4');
  return t.emit() && s.emit() && a.str() == "42" && b.str() == "24" ? 42 : 2;
}

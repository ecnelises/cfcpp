/* cf-test
purpose = "Defer registration from inside an imbue callback to the next event."
clauses = ["ios.base.callback"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
#include <streambuf>
#include <locale>
int seq;
void cb(std::ios_base::event e, std::ios_base &s, int n) {
  if (e != s.imbue_event)
    return;
  seq = seq * 10 + n;
  if (n == 2)
    s.register_callback(cb, 4);
}
struct B : std::streambuf {};
int main() {
  B b;
  std::ios s(&b);
  s.register_callback(cb, 2);
  s.imbue(std::locale::classic());
  if (seq != 2)
    return 1;
  seq = 0;
  s.imbue(std::locale::classic());
  return seq;
}

/* cf-test
purpose = "Invoke registered callbacks in reverse order at destruction."
clauses = ["ios.base.callback","ios.base.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int seq;
void cb(std::ios_base::event e, std::ios_base &s, int i) {
  if (e == s.erase_event)
    seq = seq * 10 + i;
}
int main() {
  {
    std::ios a(nullptr);
    a.register_callback(cb, 2);
    a.register_callback(cb, 4);
  }
  return seq;
}

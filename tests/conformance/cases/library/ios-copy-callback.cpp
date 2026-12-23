/* cf-test
purpose = "Erase the old callbacks before issuing the copyfmt event to those copied."
clauses = ["ios.base.callback","basic.ios.members"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
using I = std::ios_base;
int seq;
void cb(I::event e, I &s, int i) {
  if (e == I::erase_event && i == 4)
    seq = seq * 10 + i;
  if (e == I::copyfmt_event)
    seq = seq * 10 + i;
}
int main() {
  std::ios a(nullptr), b(nullptr);
  a.register_callback(cb, 2);
  b.register_callback(cb, 4);
  b.copyfmt(a);
  return seq;
}

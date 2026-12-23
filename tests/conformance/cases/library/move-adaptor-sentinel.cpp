/* cf-test
purpose = "Convert and assign a move sentinel and compute distances in both orders"
clauses = ["move.sentinel","move.sent.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int a[] = {21, 21};
  std::move_iterator i(a);
  std::move_sentinel s(a + 2);
  std::move_sentinel<const int *> e = s;
  e = s;
  if (e - i != 2 || i - e != -2 || i == s)
    return 0;
  int n = 0;
  while (i != e)
    n += *i++;
  return s == i ? n : 0;
}

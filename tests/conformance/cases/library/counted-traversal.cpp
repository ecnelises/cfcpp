/* cf-test
purpose = "Terminate a counted traversal using the default sentinel"
clauses = ["counted.iter.nav","counted.iter.cmp"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int a[] = {21, 21};
  std::counted_iterator i(a, 2);
  int n = 0;
  while (i != std::default_sentinel)
    n += *i++;
  return n;
}

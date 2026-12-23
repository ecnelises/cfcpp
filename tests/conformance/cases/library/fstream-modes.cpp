/* cf-test
purpose = "Reject incompatible modes and a second open without losing the file."
clauses = ["filebuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  using O = std::ios;
  std::filebuf b;
  if (b.close() || b.open("new", O::trunc) ||
      b.open("new", O::app | O::trunc) || b.open("new", O::in | O::out))
    return 1;
  if (!b.open("new", O::out | O::binary) || !b.is_open() ||
      b.open("other", O::out))
    return 2;
  return b.close() == &b && !b.is_open() ? 42 : 3;
}

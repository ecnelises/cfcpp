/* cf-test
purpose = "Reopen a temporary stream on a new binary file and return to input after rewind."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  if (!f)
    return 1;
  auto g = std::freopen("cf-reopen.bin", "w+b", f);
  if (!g)
    return 2;
  if (std::putc('Q', g) != 'Q')
    return 3;
  std::rewind(g);
  return std::getc(g) == 'Q' && !std::fclose(g) && !std::remove("cf-reopen.bin")
             ? 42
             : 4;
}

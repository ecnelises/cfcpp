/* cf-test
purpose = "Use a runtime function with no arguments as a file factory."
clauses = ["expr.call", "cstdio.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  auto create = &std::tmpfile;
  auto close = &std::fclose;
  auto f = create();
  if (!f)
    return 1;
  int n = std::fputc(42, f);
  return !close(f) ? n : 2;
}

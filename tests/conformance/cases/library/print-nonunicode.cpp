/* cf-test
purpose = "Use a type-erased argument list with the FILE overload of vprint_nonunicode."
clauses = ["print.fun","cstdio.syn"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <print>
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  if (!f)
    return 1;
  int x = 42;
  std::vprint_nonunicode(f, "x = {}", std::make_format_args(x));
  std::rewind(f);
  int y = 0;
  return std::fscanf(f, "x = %d", &y) == 1 && !std::fclose(f) ? y : 2;
}

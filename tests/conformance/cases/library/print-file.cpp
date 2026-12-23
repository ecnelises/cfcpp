/* cf-test
purpose = "Print into a temporary file and read the resulting newline with fgets."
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
  std::print(f, "{}=", "x");
  std::println(f, "{}", 42);
  std::rewind(f);
  char b[8]{};
  if (std::fgets(b, 8, f) != b || b[0] != 'x' || b[1] != '=' || b[2] != '4' ||
      b[3] != '2' || b[4] != '\n' || b[5])
    return 2;
  return !std::fclose(f) ? 42 : 3;
}

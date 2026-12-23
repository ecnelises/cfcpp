/* cf-test
purpose = "Write independently to stdout and stderr and flush all output streams."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
stdout = "42 ok\n"
stderr = "warn\n"
*/
#include <cstdio>
int main() {
  int count = std::fprintf(stdout, "%d %s\n", 42, "ok");
  if (std::fputs("warn", stderr) < 0 || std::fputc('\n', stderr) == EOF)
    return 1;
  return count == 6 && std::fflush(nullptr) == 0 ? 42 : 2;
}

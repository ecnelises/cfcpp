/* cf-test
purpose = "Print a line terminator without supplying a format string."
clauses = ["print.fun","cstdio.syn"]
mode = "run"
result = 42
hosted = true
years = [26]
stdout = "\n"
stderr = "\n"
*/
#include <print>
#include <cstdio>
int main() {
  std::println(stdout);
  std::println(stderr);
  return 42;
}

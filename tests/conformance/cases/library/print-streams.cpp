/* cf-test
purpose = "Direct formatted output to distinct standard streams."
clauses = ["print.fun","cstdio.syn"]
mode = "run"
result = 42
hosted = true
years = [23,26]
stdout = "answer 2a\n"
stderr = "error !"
*/
#include <print>
#include <cstdio>
int main() {
  std::print(stderr, "error {}", "!");
  std::println(stdout, "answer {:x}", 42);
  return 42;
}

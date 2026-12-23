/* cf-test
purpose = "Report open failure via the inherited exception mask."
clauses = ["ifstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  std::ifstream s;
  s.exceptions(std::ios::failbit);
  try {
    s.open("absent");
  } catch (const std::ios_base::failure &) {
    return !s.is_open() && s.fail() ? 42 : 1;
  }
  return 2;
}

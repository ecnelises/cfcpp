/* cf-test
purpose = "Check the duration range on the literal token before surrounding operations."
clauses = ["time.duration.literals", "lex.ext"]
mode = "diagnose"
code = "E.literal.range"
*/
#include <chrono>
using namespace std::chrono_literals;
int main() {
  auto x = sizeof(0xffff'ffff'ffff'ffffns); // cf-fail
}

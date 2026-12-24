/* cf-test
purpose = "Truncate the quotient toward zero and keep the dividend sign on the remainder."
clauses = ["cinttypes.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cinttypes>
int main() {
  auto result = std::imaxdiv(43, -2);
  return result.quot == -21 && result.rem == 1 ? std::imaxabs(-42) : 0;
}

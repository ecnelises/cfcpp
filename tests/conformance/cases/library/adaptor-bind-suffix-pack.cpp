/* cf-test
purpose = "A multi-argument suffix follows the unbound arguments in the original order"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int sum(int a, int b, int c, int d) { return a + b * 2 + c * 3 + d * 4; }
int main() { return std::bind_back(sum, 3, 7)(1, 2); }

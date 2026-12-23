/* cf-test
purpose = "Combine two literal namespaces explicitly in one scope."
clauses = ["time.duration.literals", "lex.ext", "namespace.udir"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <string>
using namespace std::string_literals;
using namespace std::chrono_literals;
int main() {
  auto x = "ab"s;
  auto t = 40s;
  return x.size() + t.count();
}

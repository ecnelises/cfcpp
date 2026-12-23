/* cf-test
purpose = "Bring both numeric seconds and string literal operators into scope through std::literals."
clauses = ["time.duration.literals", "lex.ext", "namespace.def"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <string>
using namespace std::literals;
int main() {
  auto x = "ab"s;
  auto t = 40s;
  return x.size() + t.count();
}

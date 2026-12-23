/* cf-test
purpose = "Retain both inline literal overloads with the reverse header order."
clauses = ["time.duration.literals", "lex.ext", "namespace.def"]
mode = "run"
result = 42
hosted = true
*/
#include <string>

#include <chrono>
using namespace std;
int main() {
  auto x = "ab"s;
  auto t = 40s;
  return x.size() + t.count();
}

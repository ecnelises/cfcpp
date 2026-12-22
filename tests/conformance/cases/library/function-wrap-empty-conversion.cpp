/* cf-test
purpose = "Converting an empty function of a different compatible signature preserves emptiness"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  std::function<int()> f;
  std::function<long()> g = f;
  return !g ? 42 : 1;
}

/* cf-test
purpose = "An empty function compares equal to nullptr in either operand order"
clauses = ["func.wrap.func.cap","func.wrap.func.nullptr"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  std::function<int()> f;
  return !f && f == nullptr && nullptr == f ? 42 : 0;
}

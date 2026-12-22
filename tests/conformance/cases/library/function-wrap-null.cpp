/* cf-test
purpose = "A null function pointer constructs an empty function reporting void"
clauses = ["func.wrap.func.con","func.wrap.func.targ"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  int (*p)(int) = nullptr;
  std::function<int(int)> f = p;
  return f == nullptr && f.target_type() == typeid(void) ? 42 : 0;
}

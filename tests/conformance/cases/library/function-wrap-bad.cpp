/* cf-test
purpose = "Calling an empty function throws bad_function_call"
clauses = ["func.wrap.badcall","func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  std::function<int()> f;
  try {
    return f();
  } catch (const std::bad_function_call &e) {
    return e.what() ? 42 : 0;
  }
}

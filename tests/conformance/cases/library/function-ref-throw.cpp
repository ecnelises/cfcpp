/* cf-test
purpose = "An exception from an ordinary function pointer propagates through the thunk"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int a() { throw 42; }
int main() {
  std::function_ref<int()> f = a;
  try {
    f();
  } catch (int n) {
    return n;
  }
  return 0;
}

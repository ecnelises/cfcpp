/* cf-test
purpose = "Borrow a non-null function from a function designator"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int add(int n) { return n + 1; }
int main() {
  std::function_ref<int(int)> f = add;
  return f(41);
}

/* cf-test
purpose = "Invoking a const function wrapper can mutate the stored callable"
clauses = ["func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct Add {
  int n;
  int operator()(int x) { return n += x; }
};
int main() {
  const std::function<int(int)> f = Add{39};
  f(1);
  return f(2);
}

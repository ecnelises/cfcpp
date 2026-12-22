/* cf-test
purpose = "An argument passed by value carries exclusive ownership through the erased signature"
clauses = ["func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <memory>
int main() {
  std::function<int(std::unique_ptr<int>)> f = [](std::unique_ptr<int> p) {
    return *p;
  };
  return f(std::make_unique<int>(42));
}

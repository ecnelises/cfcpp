/* cf-test
purpose = "A static pointer to a bool member can supply a predicate"
clauses = ["func.not.fn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct X {
  bool good;
};
int main() {
  auto f = std::not_fn<&X::good>();
  return f(X{false}) ? 42 : 0;
}

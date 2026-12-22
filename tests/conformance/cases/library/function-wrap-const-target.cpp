/* cf-test
purpose = "Const target lookup succeeds exactly for the stored functor type"
clauses = ["func.wrap.func.targ"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  int n;
  int operator()() { return n; }
};
int main() {
  const std::function<int()> f = X{42};
  return f.target<X>() && !f.target<int>() ? f.target<X>()->n : 0;
}

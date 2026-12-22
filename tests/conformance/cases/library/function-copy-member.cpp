/* cf-test
purpose = "Calling a pointer to data member returns a writable reference"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct F {
  int n;
};
int main() {
  std::copyable_function<int &(F &)> f = &F::n;
  F a{41};
  ++f(a);
  return a.n;
}

/* cf-test
purpose = "Calling a pointer to data member returns a writable reference"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
struct F {
  int n;
};
int main() {
  std::move_only_function<int &(F &)> f = &F::n;
  F a{41};
  ++f(a);
  return a.n;
}

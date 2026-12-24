/* cf-test
purpose = "Inspect and invoke a user-defined deleter while evaluating a constant expression."
clauses = ["expr.const", "util.smartptr.shared.dest", "util.smartptr.getdeleter"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
struct D {
  int *v;
  constexpr void operator()(int *p) const {
    *v = *p;
    delete p;
  }
};
constexpr int f() {
  int n = 0;
  {
    std::shared_ptr<int> p(new int(42), D{&n});
    if (std::get_deleter<D>(p)->v != &n)
      return 1;
  }
  return n;
}
static_assert(f() == 42);
int main() { return f(); }

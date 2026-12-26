/* cf-test
purpose = "Support trailing return types in semantic class and function templates"
clauses = ["module.interface", "dcl.fct"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_trailing_return.cppm"]
*/
import semantic_trailing_return;

static_assert(id(7) == 7);
static_assert(noexcept(id(7)));
static_assert(!noexcept(id(7.0)));
static_assert(add_if(10, 12) == 22);
static_assert(Holder<int>::make(9).clone().get() == 9);
static_assert(Holder<int>{11}.ref() == 11);

int main() {
  Holder<int> h = Holder<int>::make(id(20));
  int v = add_if(h.get(), h.clone().ref());
  return v == 40 ? 0 : 1;
}

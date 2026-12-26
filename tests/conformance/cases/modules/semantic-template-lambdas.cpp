/* cf-test
purpose = "Instantiate closure objects and calls in imported template initializers and function bodies."
clauses = ["module.interface", "expr.prim.lambda.closure", "expr.prim.lambda.capture", "temp.inst"]
mode = "run"
result = 42
units = ["units/semantic_template_lambdas.cppm"]
*/
import semantic_template_lambdas;

using C = Calculations<40>;
static_assert(C::fixed(2) == 42 && noexcept(C::fixed(2)));
#if __cplusplus >= 202302L
static_assert(C::direct(2) == 42);
#endif
static_assert(C::sum == 42 && C::captured(2) == 42);
static_assert(C::generic(2L) == 42 && C::explicit_head(2) == 42);
static_assert(plus<20>(1) + plus<19>(2L) == 42);
static_assert(C{}.third == 42 && C{}.add(2) == 42);
static_assert(C{}.snapshot(2) == 42 && C{}.offset(2) == 42);
static_assert(indirect<40>(2) == 42 && count_up<40>() == 42);
static_assert(nested<40>(2) == 42 && make_offset<39>(1)(2) == 42);
int main() {
  int (*p)(int) noexcept = C::fixed;
  auto f = make_offset<39>(1);
  C object{};
  return p(2) + f(2L) - object.add(2);
}

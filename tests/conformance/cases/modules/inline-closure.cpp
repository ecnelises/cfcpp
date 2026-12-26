/* cf-test
purpose = "Accept interface calls, captures and signatures that involve a non-local closure."
clauses = ["basic.link", "module.interface", "expr.prim.lambda.capture"]
mode = "constexpr"
*/
export module interface_closures;
export inline constexpr auto increment = [](int i) { return i + 1; };
export constexpr int twice(decltype(increment) fn, int i) {
  return [fn, i] { return fn(fn(i)); }();
}
static_assert(twice(increment, 40) == 42);

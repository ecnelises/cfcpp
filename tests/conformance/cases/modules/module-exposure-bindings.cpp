/* cf-test
purpose = "Keep block, lambda, requirement and template parameters distinct from similarly named TU-local declarations."
clauses = ["basic.link", "module.interface", "basic.scope.block"]
mode = "run"
result = 42
units = ["units/exposure_bindings.cppm"]
*/
import exposure_bindings;
static constexpr int mask = 3;
static int n = 1;
static_assert(Addable<int>);
static_assert(Limit<>::value == 63);
static_assert(Global<>::value == 63);
static_assert(Step<>::value == 2);
int main() {
  Visible<int> v{{10, {11}}};
  if (adjusted(40) != 42 || mask != 3 || n != 1)
    return 1;
  return via_param(v.data.first) + via_lambda(v.data.second.n) +
         via_local(12) + via_capture(9);
}

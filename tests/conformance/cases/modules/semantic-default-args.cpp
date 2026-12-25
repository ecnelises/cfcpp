/* cf-test
purpose = "Round-trip constant, enum, aggregate, global-variable, and function-call default arguments on free functions and methods through semantic module interfaces."
clauses = ["module.interface", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_default_args.cppm"]
*/
import semantic_default_args;

int main() {
  if (pair_sum() != 42)
    return 1;
  if (mode_val() != 2)
    return 2;
  if (add_defaults(10) != 42)
    return 3;
  Calc c{20};
  if (c.compute(10) != 42)
    return 4;
  g_bias = 20;
  // add_defaults(0) = 0 + 10 + 20 + 22 = 52
  return add_defaults(0) - 10;
}

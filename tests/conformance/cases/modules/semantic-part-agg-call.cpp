/* cf-test
purpose = "Call a producer of aggregate defaults separately for each invocation."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_agg_call_0.cppm","units/semantic_part_agg_call.cppm"]
*/
import semantic_part_agg_call;

int main() {
  get();
  return get();
}

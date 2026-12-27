/* cf-test
purpose = "Resolve a template-valued default in the callee's head before applying it to another default or alias body."
clauses = ["module.interface", "temp.arg.template", "temp.param", "temp.alias"]
mode = "run"
result = 42
units = ["units/semantic_template_chain.cppm"]
*/
import semantic_template_chain;

int main() {
  Nested<int> a{{20}};
  Item<int> b{15};
  Two<int> c{{3, 4}};
  return a.data.value + b.value + c.values[0] + c.values[1];
}

/* cf-test
purpose = "Round-trip namespace-scope using-declarations (type, alias, object, overload set, template), using enum, and using-directives through semantic module interfaces."
clauses = ["module.interface", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_using.cppm"]
*/
import semantic_using;

int main() {
  api::Vec2 v{static_cast<api::IntAlias>(api::Red),
              static_cast<api::IntAlias>(api::Blue)};
  api::Box<int> b{{v.x, v.y}};
  if (api::combine(10) != 12)
    return 1;
  if (api::combine(b.data[0], b.data[1]) != 30)
    return 2;
  if (api::base_val != 2)
    return 3;
  return api::combine(b.data[0], b.data[1]) + api::combine(via_directive(10));
}

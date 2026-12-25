/* cf-test
purpose = "Import concrete class template specializations in exported functions, aliases, records, constexpr objects, and addresses."
clauses = ["module.import", "temp.inst"]
mode = "run"
result = 42
units = ["units/concrete.cppm", "units/concrete_bridge.cppm"]
*/
import concrete_bridge;

int main() {
  api::Holder h{api::make_pair(12, 30)};
  api::Node b{20, {nullptr}};
  api::Node a{22, {&b}};
  bool ok = api::sum(h.pair) == 42 && api::read_ptr(&api::origin) == 42 &&
            *api::origin_second == 32 && bridge::total(h.pair) == 42 &&
            api::walk(a) == 42;
  return ok ? 42 : 1;
}

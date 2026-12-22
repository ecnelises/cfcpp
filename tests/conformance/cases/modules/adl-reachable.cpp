/* cf-test
purpose = "An associated type makes its exported namespace function and hidden friend reachable through an indirect import"
clauses = ["basic.lookup.argdep","module.reach","module.import"]
mode = "run"
result = 42
units = ["units/entities.cppm","units/bridge.cppm"]
*/
import bridge;
int main() {
  auto x = make_item();
  return value(x) == 21 ? twice(x) : 0;
}

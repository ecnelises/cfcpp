/* cf-test
purpose = "Import class templates with floating-point, enum, and nullptr_t parameters and defaults through semantic modules"
clauses = ["temp.arg.nontype", "module.import"]
mode = "run"
result = 42
units = ["units/nonintegral.cppm"]
*/
import nonintegral;

int main() {
  Pair<> p{};
  HighBadge h{};
  Badge<> l{};
  DefaultNull n{};
  if (!n.is_null)
    return 1;
  // p.sum = 3.5 -> * 2 = 7; + 30 + 10 - 5 = 42
  return static_cast<int>(p.sum * 2.0) + static_cast<int>(h.level) +
         static_cast<int>(l.level) - 5;
}

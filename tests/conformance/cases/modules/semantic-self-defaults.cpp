/* cf-test
purpose = "Import ordinary and template aggregates with earlier-field and this-dependent default member initializers through semantic modules"
clauses = ["class.mem", "module.import"]
mode = "run"
result = 42
units = ["units/self_defaults.cppm"]
*/
import self_defaults;

int main() {
  Seq s{};
  TSeq<> t{};
  // s: 10 + 15 + 17 = 42; t: 10 + 15 + 30 = 55
  return s.a + s.b + s.c + (t.z - t.y - t.x - 5);
}

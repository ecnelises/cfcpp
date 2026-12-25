/* cf-test
purpose = "Preserve constant scalar and aggregate default member initializers on anonymous union fields across semantic module interfaces."
clauses = ["class.union.anon", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_anon_union_init.cppm"]
*/
import semantic_anon_union_init;

constexpr int check_const() {
  ScalarInit s{};
  AggInit ag{};
  WithDefaultCtor wc{};
  if (s.tag != 1 || s.a != 42 || wc.v != 42)
    return 1;
  return ag.p.x + ag.p.y;
}

static_assert(check_const() == 42);

int main() {
  ScalarInit s{};
  AggInit ag{};
  WithDefaultCtor wc{};
  ScalarInit override_s{2, {10}};
  if (s.a != 42 || wc.v != 42 || override_s.tag != 2 || override_s.a != 10)
    return 1;
  return ag.p.x + ag.p.y;
}

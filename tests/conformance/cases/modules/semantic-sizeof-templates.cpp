/* cf-test
purpose = "Round-trip sizeof(T) and alignof(T) on type parameters in alias and aggregate class templates through semantic module interfaces."
clauses = ["module.interface", "temp.alias", "expr.sizeof", "expr.alignof"]
mode = "run"
result = 42
units = ["units/semantic_sizeof_templates.cppm"]
*/
import semantic_sizeof_templates;

static_assert(sizeof(Bytes<int>) == sizeof(int));
static_assert(sizeof(SelfArr<short>) == sizeof(short) * sizeof(short));
static_assert(Metrics<Pair>{}.size == sizeof(Pair));
static_assert(Metrics<Pair>{}.align == alignof(Pair));
static_assert(Metrics<Pair>{}.combined == sizeof(Pair) + alignof(Pair));

int main() {
  Metrics<Pair> m;
  Metrics<int, 10> m2;
  return int(sizeof(Bytes<int>)) + int(sizeof(SelfArr<short>)) + m.size +
         m.align + m2.combined;
}

/* cf-test
purpose = "Semantic modules support dependent qualified static members and enumerators (T::value) across concepts, variable templates, class templates, and function templates."
clauses = ["module.interface", "temp.dep.expr"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_type_member.cppm"]
*/
import semantic_type_member;

struct BaseCfg {
  static constexpr int value = 10;
};

struct Cfg : BaseCfg {
  static constexpr int size = 4;
  enum { tag = 14 };
};

static_assert(PositiveTag<Cfg>);
static_assert(!PositiveTag<struct Bad>);
static_assert(doubled_value<Cfg> == 20);
static_assert(extract_sum<Cfg>() == 24);

constexpr SizedBuf<Cfg> buf{{1, 2, 3, 4}};
static_assert(sizeof(buf.data) == 4 * sizeof(int));
static_assert(buf.total() == 14);

int main() {
  SizedBuf<Cfg> rbuf{{1, 2, 3, 4}};
  int ok = PositiveTag<Cfg> && doubled_value<Cfg> == 20 &&
           extract_sum<Cfg>() == 24 && rbuf.total() == 14;
  return ok ? doubled_value<Cfg> + extract_sum<Cfg>() - rbuf.data[1] : 1;
}

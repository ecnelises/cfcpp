/* cf-test
purpose = "Link module objects to their definitions across a re-export, including a completed array and an inline constant."
clauses = ["basic.link", "module.import", "module.reach", "dcl.align"]
mode = "run"
result = 42
units = ["units/counters.cppm", "units/counters_api.cppm", "units/counters_part.cppu"]
*/
import counters_api;
using namespace meter;
static_assert(limit == 42 && minimum == -3 && ready);
static_assert(mask == ~0ULL && scale == 0.5 && none == nullptr);
static_assert(sizeof(queue) == sizeof(Batch<int, 2>));
int main() {
  if (&count != same() || &mask != shared()) return 1;
  return count + adjust() + ticks + queue[1] + pair.high + lane;
}

/* cf-test
purpose = "Inspect a constexpr aggregate and multidimensional array from another module, and preserve the address of an inline subobject."
clauses = ["module.reach", "expr.const", "basic.link"]
mode = "run"
result = 42
units = ["units/readings.cppm"]
*/
import readings;
static_assert(label[0] == 't' && label[4] == 0);
static_assert(frame.cells[1].valid && frame.extra == nullptr);
static_assert(offsets[1][1] + offsets[0][1] == 11);
template<Cell c> struct Pick {
  static constexpr int result = c.value;
};
static_assert(Pick<frame.cells[0]>::result == 10);
static_assert(reading.value == 42);
int main() {
  reading.cache = reading.value;
  if (reading.cache != 42) return 2;
  if (&offsets[1][1] != origin()) return 1;
  return frame.cells[0].value + frame.cells[1].value;
}

/* cf-test
purpose = "Round-trip exported user-defined literal operators through semantic module interfaces."
clauses = ["module.interface", "over.literal"]
mode = "run"
result = 42
units = ["units/semantic_udl.cppm"]
*/
import semantic_udl;

int main() {
  using namespace units;
  auto a = 10_scale;
  auto b = "abc"_len;
  auto c = 2_bias;
  return int(a + b) + c;
}

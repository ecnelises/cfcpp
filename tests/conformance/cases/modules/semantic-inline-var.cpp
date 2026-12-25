/* cf-test
purpose = "Round-trip mutable inline variables and inline static data members with constant or zero initializers through semantic module interfaces."
clauses = ["module.interface", "dcl.inline"]
mode = "run"
result = 42
units = ["units/semantic_inline_var.cppm"]
*/
import semantic_inline_var;

int main() {
  if (zero_init != 0 || counter != 10 || Box::shared != 5)
    return 1;
  zero_init = 2;
  counter += 4;
  Box::shared += 3;
  origin.a += 1;
  origin.b += 1;
  // 2 + 14 + 8 + 17 = 41? Adjust: origin becomes 8+9=17, 2+14+8+18=42 -> origin.b += 2
  origin.b += 1;
  return zero_init + read_counter() + read_shared() + read_origin_sum();
}

/* cf-test
purpose = "Round-trip exported extern \"C\" free functions through semantic module interfaces and verify C symbol linkage."
clauses = ["module.interface", "dcl.link"]
mode = "run"
result = 42
units = ["units/semantic_c_link.cppm"]
*/
import semantic_c_link;

extern "C" int c_add(int a, int b);

int main() {
  if (c_address() != &c_count || c_count != 40)
    return 3;
  c_count += 2;
  if (*c_address() != 42)
    return 4;
  if (c_add(10) != 12)
    return 1;
  if (c_mul(5, 6) != 30)
    return 2;
  return c_add(12, 30);
}

/* cf-test
purpose = "Round-trip virtual base classes and diamond multiple inheritance through semantic module interfaces."
clauses = ["module.interface", "class.mi"]
mode = "run"
result = 42
units = ["units/semantic_virtual_base.cppm"]
*/
import semantic_virtual_base;

struct SubDiamond : Diamond {
  int extra;
};

int main() {
  Diamond x;
  x.shared = 10;
  x.l = 5;
  x.r = 7;
  x.d = 6;
  Left &lr = x;
  Right &rr = x;
  if (&lr.shared != &rr.shared)
    return 1;
  if (x.tag() != 2)
    return 2;
  if (read_root(x) != 12)
    return 3;
  if (x.sum() != 28)
    return 4;
  SubDiamond sd;
  sd.shared = 1;
  sd.extra = 1;
  return x.sum() + read_root(x) + sd.shared + sd.extra;
}

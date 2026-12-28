/* cf-test
purpose = "Invoke ordinary constructors and destructors defined in a separate implementation unit, including cleanup after a throwing constructor."
clauses = ["module.interface", "module.unit", "class.ctor", "class.dtor", "except.ctor"]
mode = "run"
result = 42
units = ["units/semantic_special_members.cppm", "units/semantic_special_members.cppu"]
*/
import semantic_special_members;
static_assert(!noexcept(Token()) && noexcept(((Token *)0)->~Token()));
int main() {
  try {
    Token a;
    Token b(8);
    if (a.value + b.value != 14 || total() != 14) return 1;
    Token never(-3);
    return 2;
  } catch (int x) {
    if (x != -3) return 3;
  }
  return total();
}

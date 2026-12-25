/* cf-test
purpose = "Round-trip class-scope using enum declarations (including nested enums and explicit class specializations) across semantic module interfaces."
clauses = ["enum.udecl", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_class_using_enum.cppm"]
*/
import semantic_class_using_enum;

static_assert(static_cast<int>(Holder::A) + static_cast<int>(Holder::B) == 42);
static_assert(static_cast<int>(Holder::X) + static_cast<int>(Holder::Y) == 42);
static_assert(static_cast<int>(Tag<int>::B) == 22);

constexpr Holder h{};
constexpr Tag<int> t{};
static_assert(h.init + t.v == 42);

int main() {
  Holder rh{};
  Tag<int> rt{};
  if (static_cast<int>(Holder::X) + static_cast<int>(Holder::Y) != 42)
    return 1;
  return rh.init + rt.v;
}

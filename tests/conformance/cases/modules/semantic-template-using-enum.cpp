/* cf-test
purpose = "Round-trip class-scope using enum declarations inside semantic class templates."
clauses = ["enum.udecl", "temp.class", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_using_enum.cppm"]
*/
import semantic_template_using_enum;

static_assert(static_cast<int>(ModeBox<int>::A) +
                  static_cast<int>(ModeBox<int>::B) ==
              42);
static_assert(static_cast<int>(ModeBox<long>::A) == 20);

constexpr ModeBox<int> mb{};
static_assert(mb.value + static_cast<int>(ModeBox<int>::B) == 42);

int main() {
  ModeBox<int> rmb{};
  return rmb.value + static_cast<int>(ModeBox<int>::B);
}

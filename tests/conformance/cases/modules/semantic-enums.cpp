/* cf-test
purpose = "Import scoped, unscoped, and opaque fixed-base enumerations through a semantic module interface"
clauses = ["dcl.enum", "module.import"]
mode = "run"
result = 42
units = ["units/enums.cppm"]
*/
import enums;

static_assert(static_cast<int>(Color::Red) == 1);
static_assert(Fast == 10);
static_assert(Safe == 20);
static_assert(default_color == Color::Blue);

int main() {
  Config cfg{};
  cfg.color = Color::Green;
  cfg.mode = Safe;
  return score(Color::Red, Fast, cfg) + static_cast<int>(default_color) +
         forward_code(nullptr) + 5;
}

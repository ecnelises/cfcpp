/* cf-test
purpose = "Support nested enums inside semantic class templates"
clauses = ["module.interface", "dcl.enum", "temp.class"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_template_enum.cppm"]
*/
import semantic_template_enum;

using TInt = Tagged<int, 42>;
using TDouble = Tagged<double, 7>;

static_assert(static_cast<int>(TInt::Mode::Idle) == 0);
static_assert(static_cast<int>(TInt::Mode::Ready) == 42);
static_assert(static_cast<int>(TInt::Mode::Next) == 43);
static_assert(TInt::Width == sizeof(int));
static_assert(TInt::Twice == sizeof(int) * 2);

static_assert(static_cast<int>(TDouble::Mode::Ready) == 7);
static_assert(static_cast<int>(TDouble::Mode::Next) == 8);
static_assert(TDouble::Width == sizeof(double));
static_assert(TDouble::Twice == sizeof(double) * 2);

int main() {
  TInt x{10};
  TInt::Mode m = TInt::Mode::Ready;
  return (x.value == 10 && static_cast<int>(m) == 42 &&
          TInt::Width == sizeof(int) && TDouble::Twice == sizeof(double) * 2)
             ? 0
             : 1;
}

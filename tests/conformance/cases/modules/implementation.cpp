/* cf-test
purpose = "An implementation unit implicitly imports the primary interface and sees its internal helpers"
clauses = ["module.unit","module.import","module.interface","basic.link"]
mode = "run"
result = 42
units = ["units/math.cppm","units/math.cppu"]
*/
import example.math;
static_assert(twice(21) == 42);
int main() {
  Word x = arithmetic::plus(40);
  return x == 42 && multiply(7) == 42 ? scale(data) : 0;
}

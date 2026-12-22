/* cf-test
purpose = "The primary interface re-exports the interface partition and its class"
clauses = ["module.unit","module.interface","module.import"]
mode = "run"
result = 42
units = ["units/core.cppm","units/calc.cppm"]
*/
import calc;
static_assert(bias == 40);
int main() { return compute(Operand{2}) == 42 ? add(2) : 0; }

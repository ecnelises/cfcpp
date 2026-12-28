/* cf-test
purpose = "Completing a class alone need not instantiate the exception specification of its move constructor."
clauses = ["module.import", "class.copy.ctor", "special", "except.spec"]
units = ["units/semantic_transfer_constraint_move_unused_exception.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_move_unused_exception;
using Y = X<int>;
int main() { return sizeof(Y) ? 42 : 1; }

/* cf-test
purpose = "Restore the precise interval of a base subobject in a module constant and recover the array when casting back."
clauses = ["module.interface", "expr.static.cast", "conv.ptr", "expr.add"]
mode = "run"
result = 42
units = ["units/base_addresses.cppm"]
*/
import base_addresses;
static_assert(past - sub == 1);
static_assert(&static_cast<const Pair &>(ref) == pairs);
constexpr auto restored = static_cast<const Pair *>(sub);
static_assert(restored - pairs == 1 && restored[-1].value == 11);
#if __cplusplus >= 202603L
static_assert(static_cast<const Base *>(raw) == sub);
#endif
int main() { return ref.value + sub->value; }

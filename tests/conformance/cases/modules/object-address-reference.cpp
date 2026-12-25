/* cf-test
purpose = "An imported constant reference binding can supply the value or address of its referent."
clauses = ["module.reach", "expr.const", "basic.link"]
mode = "constexpr"
units = ["units/addresses.cppm"]
*/
import addresses;
static_assert(&current == counter);
static_assert(&start == values && start == 10);
static_assert(length == 2);

/* cf-test
purpose = "A constant pointer object needs constexpr even when its initializer is a null pointer constant."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
int *const address = nullptr;
static_assert(address == nullptr); // cf-fail

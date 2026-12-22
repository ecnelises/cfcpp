/* cf-test
purpose = "Before C++26, usual arithmetic conversions between different unscoped enums are deprecated but valid."
clauses = ["expr.arith.conv"]
mode = "constexpr"
years = [20,23]
*/
enum A { a = 40 };
enum B { b = 2 };
static_assert(a + b == 42 && b + 1.0 == 3.0);

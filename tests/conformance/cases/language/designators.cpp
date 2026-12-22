/* cf-test
purpose = "A designated initializer list initializes members in declaration order and value-initializes omitted members."
clauses = ["dcl.init.aggr"]
mode = "constexpr"
*/
struct Pixel { int x; int y; int z; };
constexpr Pixel p{.x = 19, .z = 23};
static_assert(p.x + p.z == 42 && p.y == 0);

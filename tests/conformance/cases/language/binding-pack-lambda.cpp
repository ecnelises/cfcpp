/* cf-test
purpose = "A local structured binding pack in a generic lambda belongs to a templated call operator."
clauses = ["dcl.pre", "dcl.struct.bind", "temp.pre", "temp.variadic"]
mode = "constexpr"
years = [26]
*/
struct Trio { int a, b, c; };
constexpr auto sum = [](auto value) {
  auto [...parts] = value;
  return (0 + ... + parts);
};
static_assert(sum(Trio{20, 1, 21}) == 42);

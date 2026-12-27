/* cf-test
purpose = "Check the trailing standard conversion after a constexpr conversion function and discard invalid dependent arguments in requirements."
clauses = ["temp.arg.nontype", "expr.const", "class.conv.fct", "temp.deduct", "expr.prim.req.type"]
mode = "run"
result = 42
*/
struct Exact { constexpr operator double() const { return 42.0; } };
struct Integral { constexpr operator int() const { return 42; } };
template<double D> struct Value { static constexpr double value = D; };
template<auto Arg> concept Accepts = requires { typename Value<Arg>; };
template<auto N> using Alias = Value<N>;
template<auto Arg> concept Through = requires { typename Alias<Arg>; };
static_assert(Accepts<Exact{}> && !Accepts<Integral{}> && !Accepts<42>);
static_assert(Through<42.0> && !Through<42>);
int main() { return static_cast<int>(Value<Exact{}>::value); }

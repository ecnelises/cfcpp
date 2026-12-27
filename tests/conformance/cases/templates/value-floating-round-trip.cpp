/* cf-test
purpose = "Separate C++26 exact floating constant argument conversions from the range check for ordinary list-initialization."
clauses = ["temp.arg.nontype", "expr.const.const", "dcl.init.list", "conv.double"]
mode = "run"
years = [26]
result = 42
*/
template<float N> struct Slot { static constexpr float n = N; };
template<double X> concept Exact = requires { typename Slot<X>; };
static_assert(Exact<0.5> && Exact<-0.0> && Exact<0x1p-149>);
static_assert(!Exact<0.1> && !Exact<0x1p-150> && !Exact<16777217.0>);
constexpr float rounded{0.1};
static_assert(rounded > 0.0f);
int main() { return int(Slot<42.0>::n); }

/* cf-test
purpose = "C++26 permits promotions and exact floating-point conversions in converted constant expressions."
clauses = ["temp.arg.nontype", "expr.const", "conv.double", "conv.fpprom"]
mode = "diagnose"
[cxx20]
code = "E.type.constant-conversion"
[cxx23]
code = "E.type.constant-conversion"
[cxx26]
mode = "run"
result = 42
clauses = ["temp.arg.nontype", "expr.const.const", "conv.double", "conv.fpprom"]
*/
template<double X> struct Wide { static constexpr double n = X; };
template<float Y> struct Narrow { static constexpr float n = Y; };
int main() {
  return int(Wide<20.5f>::n + Narrow<21.5>::n); // cf-fail
}

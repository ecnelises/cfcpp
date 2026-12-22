/* cf-test
purpose = "A floating argument preserves its value and selects a distinct specialization"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
template <double v> struct F {
  static constexpr double value = v;
};
int main() { return F<42.5>::value > F<42.0>::value ? 42 : 1; }

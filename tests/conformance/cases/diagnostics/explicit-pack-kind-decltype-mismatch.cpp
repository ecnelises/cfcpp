/* cf-test
purpose = "An unevaluated type cannot supply a constant argument."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int... V> int pick() { return 19; }
int main() {
  return pick<decltype(42)>(); // cf-fail
}

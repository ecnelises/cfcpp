/* cf-test
purpose = "Reject a pair of converted values for a type pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... U> int pick() { return 11; }
int main() {
  return pick<int(12), int{30}>(); // cf-fail
}

/* cf-test
purpose = "Reject a literal argument for a type parameter pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... U> int pick() { return 11; }
int main() {
  return pick<42>(); // cf-fail
}

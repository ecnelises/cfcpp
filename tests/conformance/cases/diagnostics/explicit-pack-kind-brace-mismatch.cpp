/* cf-test
purpose = "A list conversion cannot supply a type argument."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... U> int pick() { return 11; }
int main() {
  return pick<int{42}>(); // cf-fail
}

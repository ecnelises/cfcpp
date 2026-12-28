/* cf-test
purpose = "Reject deduction solely from a list containing a non-final expansion."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T> struct List {};
template<class... U> int choose(List<U..., int>) { return sizeof...(U); }
int main() {
  return choose(List<char, int>{}); // cf-fail
}

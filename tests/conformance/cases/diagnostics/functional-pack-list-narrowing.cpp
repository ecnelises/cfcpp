/* cf-test
purpose = "A functional conversion with braces diagnoses narrowing in the substituted scalar target."
clauses = ["expr.type.conv", "temp.inst"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class T, class U> T convert_value(U x) {
  return T{x}; // cf-fail
}
int main() { return convert_value<int>(1.5); }

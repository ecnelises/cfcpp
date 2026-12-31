/* cf-test
purpose = "Value initialization after an empty argument expansion cannot create a reference without a referent."
clauses = ["expr.type.conv", "temp.inst"]
mode = "diagnose"
code = "E.type.reference"
*/
template<class T, class... A> void initialize(A... args) {
  (void)T(args...); // cf-fail
}
int main() { initialize<int &>(); }

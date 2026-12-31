/* cf-test
purpose = "An expanded argument list with two expressions cannot initialize a scalar."
clauses = ["expr.type.conv", "temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
template<class T, class... A> T make_value(A... args) {
  return T(args...); // cf-fail
}
int main() { return make_value<int>(1, 2); }

/* cf-test
purpose = "Exclude explicit conversions in copy initialization"
clauses = ["temp.deduct.conv","over.match.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct X {
  template <class U> explicit operator U() const { return U(42); }
};
int main() {
  int i = X{}; // cf-fail
  return i;
}

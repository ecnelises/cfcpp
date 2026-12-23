/* cf-test
purpose = "Do not compare final reference bindings after different constructor conversions"
clauses = ["over.ics.rank","over.ics.user"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  X(int i) {}
};
struct Y {
  Y(int i) {}
};
int f(X &&);
int f(const Y &);
int main() {
  return f(1); // cf-fail
}

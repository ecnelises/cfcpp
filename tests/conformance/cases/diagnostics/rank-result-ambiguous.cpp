/* cf-test
purpose = "Different conversion functions do not share a final sequence"
clauses = ["over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  operator int() const { return 1; }
  operator long() const { return 2; }
};
int f(int);
int f(long);
int main() {
  return f(X{}); // cf-fail
}

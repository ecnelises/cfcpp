/* cf-test
purpose = "The best overload is checked for access after ranking the viable functions."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct X {
  int f(long) { return 1; }

private:
  int f(int) { return 2; }
};
int main() {
  X x;
  return x.f(42); // cf-fail
}

/* cf-test
purpose = "A type with a private non-static data member is not an aggregate."
clauses = ["class.access"]
mode = "diagnose"
code = "E.init.aggregate"
*/
class X {
  int n;
};
int main() {
  X x{42}; // cf-fail
}

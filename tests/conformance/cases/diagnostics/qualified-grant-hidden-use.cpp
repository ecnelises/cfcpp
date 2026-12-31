/* cf-test
purpose = "Keep the nested type private at a construction site."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Outer {
  struct Inner {
    Inner();
  };
};
Outer::Inner::Inner() {}
int main() {
  Outer::Inner i; // cf-fail
  return 42;
}

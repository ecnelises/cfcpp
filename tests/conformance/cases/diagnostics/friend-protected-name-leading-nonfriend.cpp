/* cf-test
purpose = "Reject a protected leading type of a nonfriend member definition."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct F;
struct A {
protected:
  using I = int;
  struct N {
    int x;
  };
};
struct B : A {
  friend struct F;
};
struct G {
  static int read();
};
B::I G::read() { return 42; } // cf-fail
int main() { return G::read(); }

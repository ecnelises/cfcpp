/* cf-test
purpose = "Reject a protected leading type of an ordinary function."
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
B::I read() { return 42; } // cf-fail
int main() { return read(); }

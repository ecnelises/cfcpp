/* cf-test
purpose = "Reject a protected type in the definition of an unrelated static member."
clauses = ["class.friend", "class.static.data"]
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
  static int value;
};
B::I G::value = 42; // cf-fail
int main() { return G::value; }

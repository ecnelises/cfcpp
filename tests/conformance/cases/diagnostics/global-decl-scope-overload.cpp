/* cf-test
purpose = "Limit access to the selected overload."
clauses = ["class.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
int f(int);
int f(long);
class B {
  friend int ::f(int);
  static constexpr int n = 42;
};
int f(long) { return B::n; } // cf-fail
int main() { return f(1L); }

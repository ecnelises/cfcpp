/* cf-test
purpose = "Require a corresponding overload of the global function."
clauses = ["class.friend", "dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
int f(int);
class X {
  friend int ::f(long); // cf-fail
};
int main() { return 42; }

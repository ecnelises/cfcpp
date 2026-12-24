/* cf-test
purpose = "Reject a friend type list before C++26."
clauses = ["class.friend", "class.mem"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
class A;
class B;
class X {
  friend A, B; // cf-fail
};

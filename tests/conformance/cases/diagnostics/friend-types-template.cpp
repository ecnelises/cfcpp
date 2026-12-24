/* cf-test
purpose = "Forbid a list of template friend declarations."
clauses = ["class.friend", "temp.pre"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
class X {
  template <class T> friend class A, class B; // cf-fail
};

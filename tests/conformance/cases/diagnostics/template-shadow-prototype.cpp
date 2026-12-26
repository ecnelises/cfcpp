/* cf-test
purpose = "A member prototype binds its parameters even when an earlier member is incomplete."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box {
  struct Later;
  void set(int T); // cf-fail
};

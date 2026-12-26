/* cf-test
purpose = "An unused member template cannot hide a parameter of its enclosing class."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box {
  template<class T> void set(T); // cf-fail
};

/* cf-test
purpose = "A nested class cannot hide a parameter of the enclosing class."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box {
  struct T {}; // cf-fail
};

/* cf-test
purpose = "A field declarator cannot hide its own type parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box {
  T T; // cf-fail
};

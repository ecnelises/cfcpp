/* cf-test
purpose = "A constructor declaration cannot hide an enclosing template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box {
  Box(int T); // cf-fail
};

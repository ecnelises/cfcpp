/* cf-test
purpose = "An enumerator inside a class template cannot hide the template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<int N> struct Box {
  enum Count { N }; // cf-fail
};

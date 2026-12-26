/* cf-test
purpose = "An out-of-class member template definition cannot repeat the enclosing head's parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box {
  template<class U> void set(U);
};
template<class V>
template<class V> // cf-fail
void Box<V>::set(V) {}

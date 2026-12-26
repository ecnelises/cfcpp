/* cf-test
purpose = "A local in an unused member function cannot hide a class template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> class Box {
public:
  void reset() {
    char T; // cf-fail
  }
};

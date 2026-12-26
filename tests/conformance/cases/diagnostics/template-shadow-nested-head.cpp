/* cf-test
purpose = "An earlier parameter remains in scope inside a template template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T,
         template<class T> class Container> // cf-fail
struct Box {};

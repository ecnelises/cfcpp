/* cf-test
purpose = "A template head does not permit a decltype(auto) function parameter."
clauses = ["dcl.spec.auto", "dcl.fct"]
mode = "diagnose"
code = "E.template.placeholder"
*/
template<class T>
int take(T n, decltype(auto) x); // cf-fail

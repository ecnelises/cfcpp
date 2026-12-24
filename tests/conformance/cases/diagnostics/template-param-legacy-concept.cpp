/* cf-test
purpose = "Reject a concept template parameter before C++26."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
template <template <class> concept P> struct X {}; // cf-fail

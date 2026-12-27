/* cf-test
purpose = "A lambda cannot declare a decltype(auto) parameter."
clauses = ["dcl.spec.auto", "dcl.fct"]
mode = "diagnose"
code = "E.template.placeholder"
*/
auto lambda = [](decltype(auto) x) { return x; }; // cf-fail

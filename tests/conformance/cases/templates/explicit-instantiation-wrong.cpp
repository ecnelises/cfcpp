/* cf-test
purpose = "An explicit template argument and a written parameter type must agree"
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> int f(T) {return 1;}
template int f<int>(long); // cf-fail

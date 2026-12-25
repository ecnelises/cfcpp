/* cf-test
purpose = "A specialization following explicit instantiation of the same arguments is ill-formed"
clauses = ["temp.explicit", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> int f(T) {return 1;}
extern template int f(int);
template<> int f(int) {return 0;} // cf-fail

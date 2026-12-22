/* cf-test
purpose = "Conflicting deductions for one type parameter make the aggregate candidate nonviable."
clauses = ["over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
*/
template<class T> struct Two { T a; T b; };
Two t{1, 2.0}; // cf-fail

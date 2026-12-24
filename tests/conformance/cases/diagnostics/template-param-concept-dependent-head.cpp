/* cf-test
purpose = "Reject concept-dependent constraints in nested parameter lists."
clauses = ["temp.arg.template", "temp.param", "temp.constr.concept"]
mode = "diagnose"
code = "E.template.parameter"
years = [26]
*/
template <template <class> concept P, template <class T>
            requires P<T> // cf-fail
          auto V>
          struct A {};

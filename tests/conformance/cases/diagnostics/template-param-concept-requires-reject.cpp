/* cf-test
purpose = "A concept parameter cannot have a requires clause."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template.parameter"
years = [26]
*/
template <template <class T>
            requires true
          concept P> // cf-fail
struct X {};

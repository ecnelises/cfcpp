/* cf-test
purpose = "Reject a concept with too many required arguments."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class, class>
concept Yes = true;
template <template <class> concept C> struct X {};
X<Yes> bad; // cf-fail

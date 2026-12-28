/* cf-test
purpose = "Check concept and constant parameter packs in a trailing disjunction before overload resolution."
clauses = ["temp.constr.normal", "temp.variadic", "temp.constr.fold"]
years = [26]
mode = "diagnose"
code = "E.template.fold"
*/
template<int N, template<int> concept C> struct Item {};
template<int... Ns, template<int> concept... Cs>
int check(Item<Ns, Cs>...) requires (... || Cs<Ns>); // cf-fail

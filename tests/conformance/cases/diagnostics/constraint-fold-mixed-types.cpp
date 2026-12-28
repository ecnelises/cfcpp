/* cf-test
purpose = "Reject a logical constraint fold expanding a concept pack and a type pack together even on an unused declaration."
clauses = ["temp.constr.normal", "temp.variadic", "temp.constr.fold"]
years = [26]
mode = "diagnose"
code = "E.template.fold"
*/
template<class T, template<class> concept P> struct Item {};
template<class... Ts, template<class> concept... Cs>
requires (Cs<Ts> && ...) // cf-fail
int check(Item<Ts, Cs>...);

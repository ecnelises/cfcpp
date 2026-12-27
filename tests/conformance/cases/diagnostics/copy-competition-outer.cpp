/* cf-test
purpose = "A constructor winning for the derived parameter prevents comparing final conversions from a shared conversion function."
clauses = ["over.match.copy", "over.ics.rank", "over.best.ics"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct Source;
struct Base {};
struct Derived : Base { Derived(Source &); };
struct Source { operator Derived() const; };
void pick(Base);
void pick(Derived);
void test(Source &s) {
  pick(s); // cf-fail
}

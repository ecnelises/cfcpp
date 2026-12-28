/* cf-test
purpose = "Two unrelated derived pointer results have no preferred conversion to the common base."
clauses = ["over.ics.rank", "over.match.best", "over.match.conv"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct A {};
struct B : A {};
struct C : A {};
struct X {
  operator B *() const;
  operator C *() const;
};
A *p = X{}; // cf-fail

/* cf-test
purpose = "A deleted conversion returning the nearer base pointer wins before the deletion check."
clauses = ["over.ics.rank", "over.match.best", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct A {};
struct B : A {};
struct C : B {};
struct X {
  operator B *() const = delete;
  operator C *() const;
};
A *p = X{}; // cf-fail

/* cf-test
purpose = "Disallow an elaborated friend naming a type parameter."
clauses = ["class.friend", "dcl.type.elab"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
template <class T> class X {
  friend class T; // cf-fail
};
struct A {};
X<A> x;

/* cf-test
purpose = "Check every non-elaborated friend name."
clauses = ["class.friend", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
struct A;
class X {
  friend A, Missing; // cf-fail
};

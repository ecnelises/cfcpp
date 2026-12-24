/* cf-test
purpose = "Require a simple friend name to designate a type."
clauses = ["class.friend", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
years = [26]
*/
class X {
  friend Unknown; // cf-fail
};

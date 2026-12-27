/* cf-test
purpose = "A glvalue from a conversion function cannot initialize a class through its deleted copy constructor."
clauses = ["dcl.init", "over.match.copy", "class.conv.fct", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct Value { Value(const Value &) = delete; };
struct Source { operator Value &(); };
void use(Source &source) {
  Value dest = source; // cf-fail
}

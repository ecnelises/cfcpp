/* cf-test
purpose = "A double returned from a conversion operator narrows even in a copy-list."
clauses = ["dcl.init.list", "over.match.conv"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct X { operator double() const; };
int n = {X{}}; // cf-fail

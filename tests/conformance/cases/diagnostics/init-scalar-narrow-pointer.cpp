/* cf-test
purpose = "The pointer returned from a conversion operator narrows to bool in a list."
clauses = ["dcl.init.list", "over.match.conv"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct X { operator int*() const; };
bool n{X{}}; // cf-fail

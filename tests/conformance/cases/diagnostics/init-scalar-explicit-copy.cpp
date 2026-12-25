/* cf-test
purpose = "A scalar copy-list-initialization excludes an explicit conversion operator."
clauses = ["over.match.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct X { explicit operator int() const; };
int n = {X{}}; // cf-fail

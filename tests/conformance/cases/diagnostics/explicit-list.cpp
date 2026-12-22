/* cf-test
purpose = "Copy-list-initialization cannot use the explicit constructor selected by overload resolution."
clauses = ["over.match.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct X { explicit X(int); };
X bad = {1}; // cf-fail

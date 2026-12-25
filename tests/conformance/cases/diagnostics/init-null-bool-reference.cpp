/* cf-test
purpose = "A reference to bool cannot bind by the direct-initialization rule for scalar bool."
clauses = ["dcl.init", "conv.bool", "dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
const bool& b(nullptr); // cf-fail

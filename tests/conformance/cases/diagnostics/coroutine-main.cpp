/* cf-test
purpose = "Reject a coroutine definition of main."
clauses = ["dcl.fct.def.coroutine"]
mode = "diagnose"
code = "E.coroutine.context"
*/
#include <coroutine>
int main() { co_return 42; } // cf-fail

/* cf-test
purpose = "Redeclarations in the same translation unit must have compatible exception specifications."
clauses = ["except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
void f() noexcept;
void f(); // cf-fail

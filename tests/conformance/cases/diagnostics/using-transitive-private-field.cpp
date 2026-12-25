/* cf-test
purpose = "An external object does not expose a field through a private intermediate using-declaration."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base { int n=42; };
struct M: Base { private: using Base::n; };
struct D: M {};
int main(){ D d; return d.n; } // cf-fail

/* cf-test
purpose = "A field explicitly qualified with the original protected declaration retains that access."
clauses = ["namespace.udecl", "class.access.spec", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base { protected: int n=42; };
struct M: Base { public: using Base::n; };
struct D: M {};
int main(){ D d; return d.Base::n; } // cf-fail

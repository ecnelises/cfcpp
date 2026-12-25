/* cf-test
purpose = "The C++20 placement check follows partial ordering while later drafts restrict the candidate set first."
clauses = ["dcl.meaning", "temp.explicit", "temp.deduct.decl", "basic.lookup.unqual"]
mode = "accept"
[cxx20]
mode = "diagnose"
code = "E.template.specialization"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
namespace extra { template<class T> int f(T*) { return 17; } }
using namespace extra;
template<class T> int f(T) { return 42; }
template int f(int*); // cf-fail
int main() { int n = 0; return ::f(&n); }

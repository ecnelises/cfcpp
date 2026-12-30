/* cf-test
purpose = "Reject instantiation outside an enclosing namespace."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace N {
template<class T> T v = 42;
}
namespace M {
template int N::v<int>; // cf-fail
}
int main() { return 42; }

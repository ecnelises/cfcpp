/* cf-test
purpose = "Match a definition in an explicitly anchored namespace."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
int i = 42;
namespace N {
int g();
}
int ::N::g() { return 42; }
int main() { return N::g(); }

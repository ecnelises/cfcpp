/* cf-test
purpose = "Match a globally qualified function returning a pointer."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
int i = 42;
namespace N {
int *g();
}
int * ::N::g() { return &i; }
int main() { return *N::g(); }

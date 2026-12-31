/* cf-test
purpose = "Match a global declarator against a member of an inline namespace."
clauses = ["dcl.meaning", "namespace.def"]
mode = "run"
result = 42
*/
inline namespace N {
int g();
}
int ::g() { return 42; }
int main() { return g(); }

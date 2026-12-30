/* cf-test
purpose = "Form a multidimensional external array with a known inner bound."
clauses = ["dcl.array"]
mode = "run"
result = 42
*/
struct S;
extern S table[][2];
int main() { return 42; }

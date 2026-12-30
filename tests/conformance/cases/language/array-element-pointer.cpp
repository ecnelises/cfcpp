/* cf-test
purpose = "Declare a pointer to an array of incomplete elements."
clauses = ["dcl.array"]
mode = "run"
result = 42
*/
struct S;
S (*p)[3];
int main() { return 42; }

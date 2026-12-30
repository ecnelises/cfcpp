/* cf-test
purpose = "Define and initialize a previously declared array after completing its class."
clauses = ["basic.types", "dcl.array"]
mode = "run"
result = 42
*/
struct S;
extern S a[2];
struct alignas(16) S {
  int i;
};
S a[2] = {{21}, {21}};
int main() { return a[0].i + a[1].i; }

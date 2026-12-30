/* cf-test
purpose = "Define the const external array after declaring its element class."
clauses = ["basic.types", "basic.def"]
mode = "run"
result = 42
*/
struct S;
extern const S a[];
struct S {
  int i;
};
const S a[] = {{42}};
int main() { return a[0].i; }

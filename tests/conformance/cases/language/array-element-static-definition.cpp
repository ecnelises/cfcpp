/* cf-test
purpose = "Define a static member array after completion."
clauses = ["basic.types", "class.static.data"]
mode = "run"
result = 42
*/
struct S;
struct C {
  static S a[2];
};
struct alignas(16) S {
  int i;
};
S C::a[2] = {{21}, {21}};
int main() { return C::a[0].i + C::a[1].i; }

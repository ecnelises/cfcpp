/* cf-test
purpose = "Pass a bounded array to a reference to an unknown-bound array."
clauses = ["basic.types", "dcl.ref"]
mode = "run"
result = 42
*/
struct S;
using A = S[];
int foo(A &);
struct alignas(16) S {
  int i;
};
int foo(A &a) { return a[0].i; }
int main() {
  S arr[1] = {{42}};
  return foo(arr);
}

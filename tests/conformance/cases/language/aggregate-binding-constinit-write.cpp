/* cf-test
purpose = "Modify the non-const target of a constinit reference element after startup."
clauses = ["dcl.constinit"]
mode = "run"
result = 42
*/
struct R {
  int &&n;
};
constinit R r{41};
int main() { return ++r.n; }

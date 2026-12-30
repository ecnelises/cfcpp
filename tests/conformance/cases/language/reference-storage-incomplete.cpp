/* cf-test
purpose = "Bind a forward-declared class object without inspecting its value."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
struct S;
extern S s;
constexpr const S &r = s;
struct S {
  int n;
};
S s{42};
int main() { return r.n; }

/* cf-test
purpose = "Keep a namespace-qualified class alias as a return type."
clauses = ["class.qual", "dcl.fct"]
mode = "run"
result = 42
*/
struct B {
  int k;
};
namespace N {
using X = B;
}
N::X(f)() { return B{42}; }
int main() { return f().k; }

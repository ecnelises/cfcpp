/* cf-test
purpose = "A block namespace alias can hide an outer alias"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace one {
int n = 1;
}
namespace two {
int n = 42;
}
namespace v = one;
int main() {
  namespace v = two;
  return v::n;
}

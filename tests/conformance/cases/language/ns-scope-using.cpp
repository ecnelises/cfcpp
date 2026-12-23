/* cf-test
purpose = "A using directive can name a qualified alias"
clauses = ["namespace.alias","namespace.udir"]
mode = "run"
result = 42
*/
namespace Outer {
namespace N {
int n = 42;
}
namespace S = N;
} // namespace Outer
int main() {
  using namespace Outer::S;
  return n;
}

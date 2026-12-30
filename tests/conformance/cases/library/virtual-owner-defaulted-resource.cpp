/* cf-test
purpose = "Delay the default deleter through a virtual destructor defaulted on its first declaration."
clauses = ["unique.ptr.single.dtor", "unique.ptr.dltr.dflt"]
mode = "run"
result = 42
*/
#include <memory>
struct X;
struct D {
  virtual ~D() = default;
  std::unique_ptr<X> p;
};
int main() { return 42; }

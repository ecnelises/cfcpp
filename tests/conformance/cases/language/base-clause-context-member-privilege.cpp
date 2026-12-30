/* cf-test
purpose = "A nested class retains its ordinary access to a private enclosing type."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class Outer {
  struct Secret {
    int n = 42;
  };

public:
  struct X;
};
struct Outer::X : Secret {};
int main() { return Outer::X{}.n; }

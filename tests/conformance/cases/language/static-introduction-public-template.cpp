/* cf-test
purpose = "Name the selected static overload from an unrelated class template."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
struct Root {
protected:
  static int f(int n) { return n + 1; }
};
template<class H> struct Client {
  static int run() { return H::f(41); }
};
class Top : private Root {
public:
  using Root::f;
  static int f(void *) { return 2; }
};
int main() { return Client<Top>::run(); }

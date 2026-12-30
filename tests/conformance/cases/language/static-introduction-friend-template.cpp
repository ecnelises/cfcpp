/* cf-test
purpose = "Use the naming class after substitution in a friend template."
clauses = ["class.friend", "temp.friend"]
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
  template<class> friend struct Client;
  using Root::f;
  static int f(void *) { return 2; }
};
int main() { return Client<Top>::run(); }

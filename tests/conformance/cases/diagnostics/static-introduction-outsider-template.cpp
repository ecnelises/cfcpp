/* cf-test
purpose = "Reject a dependent static call lacking friendship."
clauses = ["class.friend", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct Root {
protected:
  static int f(int n) { return n + 1; }
};
template<class H> struct Client {
  static int run() { return H::f(41); } // cf-fail
};
class Top : private Root {

  using Root::f;
  static int f(void *) { return 2; }
};
int main() { return Client<Top>::run(); }

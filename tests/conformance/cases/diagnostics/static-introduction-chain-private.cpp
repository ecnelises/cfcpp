/* cf-test
purpose = "Reject an introduction through a private intermediate using-declaration."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct Root {
protected:
  static int f(int n) { return n + 1; }
};
struct Mid : private Root {
private:
  using Root::f;
};
struct Top : private Mid {
public:
  using Mid::f; // cf-fail
};
int main() { return Top::f(41); }

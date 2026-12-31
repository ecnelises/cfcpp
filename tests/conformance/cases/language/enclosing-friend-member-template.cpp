/* cf-test
purpose = "Call a later member template with explicit arguments through the enclosing object."
clauses = ["class.mem", "class.nest"]
mode = "run"
result = 42
*/
struct Host {
  struct Middle {
    struct Guard {
      Host &host;
      explicit Guard(Host &h) : host(h) {}
      virtual ~Guard() { host.add<int>(); }
    };
  };
  int n = 1;
  template<class T> void add() { n += 41; }
};
int main() {
  Host h;
  {
    Host::Middle::Guard g(h);
  }
  return h.n;
}

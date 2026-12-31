/* cf-test
purpose = "A non-static enclosing field still requires an object inside a nested virtual destructor."
clauses = ["class.mem", "class.nest"]
mode = "diagnose"
code = "E.sema"
*/
struct Host {
  struct Middle {
    struct Guard {
      Host &host;
      explicit Guard(Host &h) : host(h) {}
      virtual ~Guard() { n += 41; } // cf-fail
    };
  };
  int n = 1;
};
int main() {
  Host h;
  {
    Host::Middle::Guard g(h);
  }
  return h.n;
}

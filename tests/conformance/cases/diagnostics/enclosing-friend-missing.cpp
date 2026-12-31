/* cf-test
purpose = "Reject a missing member after completing all levels of enclosing classes."
clauses = ["class.mem", "class.nest"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct Host {
  struct Middle {
    struct Guard {
      Host &host;
      explicit Guard(Host &h) : host(h) {}
      virtual ~Guard() { host.nope += 41; } // cf-fail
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

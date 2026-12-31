/* cf-test
purpose = "Locate a later static member by qualification from two levels of nesting."
clauses = ["class.mem", "class.nest"]
mode = "run"
result = 42
*/
struct Host {
  struct Middle {
    struct Guard {
      Host &host;
      explicit Guard(Host &h) : host(h) {}
      virtual ~Guard() { Host::n += 41; }
    };
  };
  inline static int n = 1;
};
int main() {
  Host h;
  {
    Host::Middle::Guard g(h);
  }
  return h.n;
}

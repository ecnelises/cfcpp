/* cf-test
purpose = "An unqualified enumerator may be declared later in the enclosing class."
clauses = ["class.mem", "class.nest"]
mode = "run"
result = 42
*/
struct Host {
  struct Middle {
    struct Guard {
      Host &host;
      explicit Guard(Host &h) : host(h) {}
      virtual ~Guard() { host.n += Answer; }
    };
  };
  int n = 1;
  enum { Answer = 41 };
};
int main() {
  Host h;
  {
    Host::Middle::Guard g(h);
  }
  return h.n;
}

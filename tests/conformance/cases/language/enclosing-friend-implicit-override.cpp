/* cf-test
purpose = "An implicitly virtual overriding destructor sees through two enclosing classes."
clauses = ["class.mem", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual ~Base() {};
};
struct Host {
  struct Middle {
    struct Guard : Base {
      Host &host;
      explicit Guard(Host &h) : host(h) {}
      ~Guard() { host.n += 41; }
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

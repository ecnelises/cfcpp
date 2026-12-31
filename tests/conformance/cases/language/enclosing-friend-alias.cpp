/* cf-test
purpose = "Resolve a later type alias in a nested virtual destructor."
clauses = ["class.mem", "class.nest"]
mode = "run"
result = 42
*/
struct Host {
  struct Guard {
    Host &host;
    explicit Guard(Host &h) : host(h) {}
    virtual ~Guard() { host.n += sizeof(X) == sizeof(int) ? 41 : 0; }
  };
  int n = 1;
  using X = int;
};
int main() {
  Host h;
  {
    Host::Guard g(h);
  }
  return h.n;
}

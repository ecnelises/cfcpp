/* cf-test
purpose = "Reject a call to a later deleted member function from a nested virtual destructor."
clauses = ["class.mem", "class.dtor"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Host {
  struct Guard {
    Host &host;
    explicit Guard(Host &h) : host(h) {}
    virtual ~Guard() { host.add(); } // cf-fail
  };
  int n = 1;
  void add() = delete;
};
int main() {
  Host h;
  {
    Host::Guard g(h);
  }
  return h.n;
}

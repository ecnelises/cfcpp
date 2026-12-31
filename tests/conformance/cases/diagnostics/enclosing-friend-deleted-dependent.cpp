/* cf-test
purpose = "Check a deleted later member of the enclosing specialization."
clauses = ["class.mem", "class.dtor"]
mode = "diagnose"
code = "E.overload.deleted"
*/
template<class T> struct Host {
  struct Guard {
    Host &host;
    explicit Guard(Host &h) : host(h) {}
    virtual ~Guard() { host.add(); } // cf-fail
  };
  int n = 1;
  void add() = delete;
};
int main() {
  Host<int> h;
  {
    Host<int>::Guard g(h);
  }
  return h.n;
}

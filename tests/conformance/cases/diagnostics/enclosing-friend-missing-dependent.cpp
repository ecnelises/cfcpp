/* cf-test
purpose = "Reject a missing dependent field on instantiation of a nested destructor."
clauses = ["class.mem", "class.dtor"]
mode = "diagnose"
code = "E.lookup.member"
*/
template<class T> struct Host {
  struct Guard {
    Host &host;
    explicit Guard(Host &h) : host(h) {}
    virtual ~Guard() { host.nope += 41; } // cf-fail
  };
  int n = 1;
};
int main() {
  Host<int> h;
  {
    Host<int>::Guard g(h);
  }
  return h.n;
}

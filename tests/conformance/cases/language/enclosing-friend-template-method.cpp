/* cf-test
purpose = "Resolve a later non-static member call of a class template from the nested destructor."
clauses = ["class.mem", "class.dtor"]
mode = "run"
result = 42
*/
template<class T> struct Host {
  struct Guard {
    Host &host;
    explicit Guard(Host &h) : host(h) {}
    virtual ~Guard() { host.add(); }
  };
  int n = 1;
  void add() { n += 41; }
};
int main() {
  Host<int> h;
  {
    Host<int>::Guard g(h);
  }
  return h.n;
}

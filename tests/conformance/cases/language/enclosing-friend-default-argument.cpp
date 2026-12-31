/* cf-test
purpose = "Use a default argument on a function declared later in the enclosing class template."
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
  void add(int q = 41) { n += q; }
};
int main() {
  Host<int> h;
  {
    Host<int>::Guard g(h);
  }
  return h.n;
}

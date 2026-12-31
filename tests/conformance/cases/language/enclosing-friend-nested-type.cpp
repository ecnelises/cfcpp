/* cf-test
purpose = "A nested virtual body can apply sizeof to a later member type of its enclosing class template."
clauses = ["class.mem", "class.nest"]
mode = "run"
result = 42
*/
template<class T> struct Host {
  struct Guard {
    Host &host;
    explicit Guard(Host &h) : host(h) {}
    virtual ~Guard() { host.n += sizeof(Later) == sizeof(int) ? 41 : 0; }
  };
  int n = 1;
  struct Later {
    int x;
  };
};
int main() {
  Host<int> h;
  {
    Host<int>::Guard g(h);
  }
  return h.n;
}

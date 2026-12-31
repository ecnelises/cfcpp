/* cf-test
purpose = "A nested virtual destructor of a specialization may update a later private field."
clauses = ["class.mem", "class.access.nest"]
mode = "run"
result = 42
*/
template<class T> struct Host {
  struct Guard {
    Host &host;
    explicit Guard(Host &h) : host(h) {}
    virtual ~Guard() { host.n += 41; }
  };

private:
  int n = 1;

public:
  int value() { return n; }
};
int main() {
  Host<int> h;
  {
    Host<int>::Guard g(h);
  }
  return h.value();
}

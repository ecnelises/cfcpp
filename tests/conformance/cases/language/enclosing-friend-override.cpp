/* cf-test
purpose = "A destructor declared with override sees the complete enclosing class."
clauses = ["class.mem", "class.virtual"]
mode = "run"
result = 42
*/
struct Host {
  struct B {
    virtual ~B() {}
  };
  struct Listener : B {
    Listener *const next;
    Host &host;
    explicit Listener(Host &h) : next(h.current), host(h) {
      host.current = this;
    }
    ~Listener() override { host.current = next; }
  };

private:
  friend struct Listener;
  Listener *current = nullptr;

public:
  bool empty() { return !current; }
};
int main() {
  Host h;
  {
    Host::Listener l(h);
    if (h.empty())
      return 1;
  }
  return h.empty() ? 42 : 2;
}

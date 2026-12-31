/* cf-test
purpose = "Resolve a later private helper function in a nested destructor."
clauses = ["class.mem", "class.access.nest"]
mode = "run"
result = 42
*/
struct Host {
  struct Listener {
    Listener *const next;
    Host &host;
    explicit Listener(Host &h) : next(h.current), host(h) {
      host.current = this;
    }
    virtual ~Listener() { host.restore(next); }
  };

private:
  void restore(Listener *p) { current = p; }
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

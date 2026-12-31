/* cf-test
purpose = "A nonvirtual destructor also sees enclosing members declared later."
clauses = ["class.mem", "class.dtor"]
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
    ~Listener() { host.current = next; }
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

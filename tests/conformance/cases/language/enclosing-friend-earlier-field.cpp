/* cf-test
purpose = "An earlier field of an incomplete nested pointer type stays visible in the destructor."
clauses = ["class.mem", "class.dtor"]
mode = "run"
result = 42
*/
struct Host {
  struct Listener;
  Listener *current = nullptr;
  struct Listener {
    Listener *const next;
    Host &host;
    explicit Listener(Host &h) : next(h.current), host(h) {
      host.current = this;
    }
    virtual ~Listener() { host.current = next; }
  };

private:
  friend struct Listener;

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

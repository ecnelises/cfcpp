/* cf-test
purpose = "An ordinary virtual member body of a nested class sees a later pointer field."
clauses = ["class.mem", "class.virtual"]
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
    virtual void release() { host.current = next; }
    ~Listener() { release(); }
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

/* cf-test
purpose = "A nested virtual destructor with an unknown field is diagnosed even without an instance."
clauses = ["class.mem", "class.dtor"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct Host {
  struct Listener {
    Listener *const next;
    Host &host;
    explicit Listener(Host &h) : next(h.current), host(h) {
      host.current = this;
    }
    virtual ~Listener() { host.nope = next; } // cf-fail
  };

private:
  friend struct Listener;
  Listener *current = nullptr;

public:
  bool empty() { return !current; }
};
int main() { return 42; }
